#pragma once

#include "Tree/HLD/HLD.hpp"

#include <cassert>
#include <utility>
#include <vector>

// Vertex-based Static Top Tree.
// Every original edge appears exactly once:
//   light edge -> AddEdge node
//   heavy edge -> Compress node
template <typename G, typename DP>
struct StaticTopTree {
    using Path = typename DP::Path;
    using Point = typename DP::Point;

    enum Type {
        Vertex,
        AddVertex,
        AddEdge,
        Rake,
        Compress,
    };

    struct Node {
        int l = -1;
        int r = -1;
        int p = -1;
        Type type = Vertex;

        int v = -1; // original vertex id (Vertex / AddVertex)
        int e = -1; // original edge id (AddEdge / Compress)

        Path path;
        Point point;
    };

    int n = 0;
    int m = 0;
    int root_node = -1;
    int root_vertex = -1;
    std::vector<Node> t;

    // Positions of original vertices/edges in the Static Top Tree.
    std::vector<int> vpos;
    std::vector<int> epos;

    // parent_edge[v] is the id of (parent[v], v). It is -1 at the root.
    std::vector<int> parent;
    std::vector<int> parent_edge;
    std::vector<int> heavy_child;

    // Backward-compatible constructor. Since G has no edge ids, ids [0, n-2]
    // are generated in increasing order of the child vertex.
    StaticTopTree(G& g, int root = 0) {
        _build(g, nullptr, root);
    }

    // edges[e] = {u, v}; e is used as the original edge id.
    StaticTopTree(G& g, const std::vector<std::pair<int, int>>& edges, int root = 0) {
        _build(g, &edges, root);
    }

    void update_vertex(int v) {
        assert(0 <= v && v < n);
        _update_to_root(vpos[v]);
    }

    void update_edge(int e) {
        assert(0 <= e && e < m);
        _update_to_root(epos[e]);
    }

    // Compatibility with the previous vertex-update API.
    void update(int v) {
        update_vertex(v);
    }

    Path query() const {
        assert(root_node != -1);
        return t[root_node].path;
    }

private:
    void _update(int i) {
        Node& x = t[i];
        if(x.type == Vertex) {
            x.path = DP::vertex(x.v);
        } else if(x.type == AddVertex) {
            x.path = DP::add_vertex(t[x.l].point, x.v);
        } else if(x.type == AddEdge) {
            x.point = DP::add_edge(t[x.l].path, x.e);
        } else if(x.type == Rake) {
            x.point = DP::rake(t[x.l].point, t[x.r].point);
        } else {
            assert(x.type == Compress);
            x.path = DP::compress(t[x.l].path, t[x.r].path, x.e);
        }
    }

    void _update_to_root(int i) {
        assert(i != -1);
        for(; i != -1; i = t[i].p) _update(i);
    }

    int _make(Type type, int l = -1, int r = -1) {
        int i = (int)t.size();
        t.emplace_back();
        t[i].l = l;
        t[i].r = r;
        t[i].type = type;
        if(l != -1) t[l].p = i;
        if(r != -1) t[r].p = i;
        return i;
    }

    void _set_edge(int node, int e) {
        assert(0 <= e && e < m);
        assert(epos[e] == -1);
        t[node].e = e;
        epos[e] = node;
    }

    void _build(G& g, const std::vector<std::pair<int, int>>* edges, int root) {
        n = (int)g.size();
        m = n == 0 ? 0 : n - 1;
        root_vertex = root;
        root_node = -1;
        t.clear();
        vpos.assign(n, -1);
        epos.assign(m, -1);
        parent.assign(n, -1);
        parent_edge.assign(n, -1);
        heavy_child.assign(n, -1);

        if(n == 0) {
            assert(edges == nullptr || edges->empty());
            return;
        }
        assert(0 <= root && root < n);
        assert(edges == nullptr || (int)edges->size() == m);
        t.reserve(4 * n);

        HLDecomposition<G> hld(g);
        hld.build(root);
        assert(hld.sz[root] == n);
        parent = hld.par;

        // Recover the original edge id of every parent-child pair.
        if(edges != nullptr) {
            for(int e = 0; e < m; ++e) {
                auto [u, v] = (*edges)[e];
                assert(0 <= u && u < n && 0 <= v && v < n);
                int child = -1;
                if(parent[u] == v) child = u;
                if(parent[v] == u) child = v;
                assert(child != -1);
                assert(parent_edge[child] == -1);
                parent_edge[child] = e;
            }
        } else {
            int e = 0;
            for(int v = 0; v < n; ++v) {
                if(v != root) parent_edge[v] = e++;
            }
            assert(e == m);
        }
        for(int v = 0; v < n; ++v) {
            assert(v == root || parent_edge[v] != -1);
        }

        // HLD may reorder adjacency lists, so determine the heavy child from
        // the computed subtree sizes and keep that choice explicitly.
        for(int v = 0; v < n; ++v) {
            for(int c : hld.g[v]) {
                if(parent[c] == v &&
                   (heavy_child[v] == -1 || hld.sz[c] > hld.sz[heavy_child[v]])) {
                    heavy_child[v] = c;
                }
            }
        }

        using WeightedNode = std::pair<int, int>; // {STT node, subtree weight}

        auto balanced_mid = [](const std::vector<WeightedNode>& a, int l, int r) {
            long long sum = 0;
            for(int i = l; i <= r; ++i) sum += a[i].second;
            long long left_sum = 0;
            long long best = sum;
            int mid = l;
            for(int i = l; i < r; ++i) {
                left_sum += a[i].second;
                long long d = sum - 2 * left_sum;
                if(d < 0) d = -d;
                if(d < best) {
                    best = d;
                    mid = i;
                } else {
                    break;
                }
            }
            return mid;
        };

        // Rake nodes have no original edge id of their own.
        auto build_rake = [&](auto& self, const std::vector<WeightedNode>& a,
                              int l, int r) -> int {
            if(l == r) return a[l].first;
            int mid = balanced_mid(a, l, r);
            int x = self(self, a, l, mid);
            int y = self(self, a, mid + 1, r);
            int k = _make(Rake, x, y);
            _update(k);
            return k;
        };

        // path_edge[i] is the original edge between path[i] and path[i + 1].
        // Thus a split [l, mid] | [mid + 1, r] uses path_edge[mid].
        auto build_compress = [&](auto& self, const std::vector<WeightedNode>& path,
                                  const std::vector<int>& path_edge,
                                  int l, int r) -> int {
            if(l == r) return path[l].first;
            int mid = balanced_mid(path, l, r);
            int x = self(self, path, path_edge, l, mid);
            int y = self(self, path, path_edge, mid + 1, r);
            int k = _make(Compress, x, y);
            _set_edge(k, path_edge[mid]); // boundary edge of the two clusters
            _update(k);
            return k;
        };

        auto build_path = [&](auto& self, int top) -> int {
            std::vector<WeightedNode> path;
            std::vector<int> path_edge;

            for(int v = top; v != -1; v = heavy_child[v]) {
                int hc = heavy_child[v];
                std::vector<WeightedNode> light_clusters;

                for(int c : hld.g[v]) {
                    if(parent[c] != v || c == hc) continue;

                    // A light edge is represented by exactly one AddEdge node.
                    int k = _make(AddEdge, self(self, c));
                    _set_edge(k, parent_edge[c]);
                    _update(k);
                    light_clusters.push_back({k, hld.sz[c]});
                }

                int k;
                if(light_clusters.empty()) {
                    k = _make(Vertex);
                } else {
                    int rake_root = build_rake(build_rake, light_clusters, 0,
                                               (int)light_clusters.size() - 1);
                    k = _make(AddVertex, rake_root);
                }
                t[k].v = v;
                vpos[v] = k;
                _update(k);

                int weight = hld.sz[v] - (hc == -1 ? 0 : hld.sz[hc]);
                path.push_back({k, weight});
                if(hc != -1) path_edge.push_back(parent_edge[hc]);
            }

            assert(path_edge.size() + 1 == path.size());
            return build_compress(build_compress, path, path_edge, 0,
                                  (int)path.size() - 1);
        };

        root_node = build_path(build_path, root);

        // Construction invariants: each original vertex and edge occurs once.
        for(int v = 0; v < n; ++v) {
            assert(vpos[v] != -1);
            assert(t[vpos[v]].v == v);
            assert(t[vpos[v]].type == Vertex || t[vpos[v]].type == AddVertex);
        }
        for(int e = 0; e < m; ++e) {
            assert(epos[e] != -1);
            assert(t[epos[e]].e == e);
            assert(t[epos[e]].type == AddEdge || t[epos[e]].type == Compress);
        }
    }
};
