#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using namespace std;

#include "Tree/STT/STT.hpp"

namespace {

vector<uint64_t> vertex_value;
vector<uint64_t> edge_value;

// f(v) = vertex_value[v] + sum(edge_value[e] * f(child)).
// A Path is an affine function mul * x + add along its boundary path.
struct TreeDP {
    struct Path {
        uint64_t mul = 0;
        uint64_t add = 0;
    };
    struct Point {
        uint64_t sum = 0;
    };

    static Path vertex(int v) {
        return {1, vertex_value[v]};
    }
    static Path add_vertex(Point x, int v) {
        return {1, x.sum + vertex_value[v]};
    }
    static Point add_edge(Path x, int e) {
        return {edge_value[e] * x.add};
    }
    static Point rake(Point x, Point y) {
        return {x.sum + y.sum};
    }
    static Path compress(Path x, Path y, int e) {
        return {
            x.mul * edge_value[e] * y.mul,
            x.add + x.mul * edge_value[e] * y.add,
        };
    }
};

using STT = StaticTopTree<vector<vector<int>>, TreeDP>;

uint64_t naive_tree_dp(const STT& stt) {
    vector<vector<int>> children(stt.n);
    vector<int> order{stt.root_vertex};
    for(int v = 0; v < stt.n; ++v) {
        if(stt.parent[v] != -1) children[stt.parent[v]].push_back(v);
    }
    for(int i = 0; i < (int)order.size(); ++i) {
        for(int c : children[order[i]]) order.push_back(c);
    }

    vector<uint64_t> dp = vertex_value;
    for(int i = stt.n - 1; i > 0; --i) {
        int v = order[i];
        dp[stt.parent[v]] += edge_value[stt.parent_edge[v]] * dp[v];
    }
    return dp[stt.root_vertex];
}

void check_structure(const STT& stt) {
    vector<int> vertex_count(stt.n);
    vector<int> edge_count(stt.m);

    for(const auto& x : stt.t) {
        if(x.type == STT::Vertex || x.type == STT::AddVertex) {
            assert(0 <= x.v && x.v < stt.n);
            assert(x.e == -1);
            ++vertex_count[x.v];
        } else if(x.type == STT::AddEdge || x.type == STT::Compress) {
            assert(x.v == -1);
            assert(0 <= x.e && x.e < stt.m);
            ++edge_count[x.e];
        } else {
            assert(x.type == STT::Rake);
            assert(x.v == -1 && x.e == -1);
        }
    }

    for(int v = 0; v < stt.n; ++v) {
        assert(vertex_count[v] == 1);
        assert(stt.vpos[v] != -1);
    }
    for(int e = 0; e < stt.m; ++e) {
        assert(edge_count[e] == 1);
        assert(stt.epos[e] != -1);

        int child = -1;
        for(int v = 0; v < stt.n; ++v) {
            if(stt.parent_edge[v] == e) child = v;
        }
        assert(child != -1);
        bool heavy = stt.heavy_child[stt.parent[child]] == child;
        assert(stt.t[stt.epos[e]].type == (heavy ? STT::Compress : STT::AddEdge));
    }

    int max_depth = 0;
    for(int i = 0; i < (int)stt.t.size(); ++i) {
        int depth = 0;
        for(int k = i; stt.t[k].p != -1; k = stt.t[k].p) ++depth;
        max_depth = max(max_depth, depth);
    }
    int log_n = 0;
    while((1 << log_n) < stt.n) ++log_n;
    assert(max_depth <= 8 * log_n + 8);
}

void run_case(vector<pair<int, int>> edges, int n, int root, mt19937& rng) {
    shuffle(edges.begin(), edges.end(), rng); // make edge ids unrelated to vertices
    vector<vector<int>> g(n);
    for(auto [u, v] : edges) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vertex_value.resize(n);
    edge_value.resize(max(0, n - 1));
    for(auto& x : vertex_value) x = rng();
    for(auto& x : edge_value) x = rng();

    STT stt(g, edges, root);
    check_structure(stt);
    assert(stt.query().add == naive_tree_dp(stt));

    // The old constructor remains usable, with generated edge ids.
    STT generated_id_stt(g, root);
    check_structure(generated_id_stt);
    assert(generated_id_stt.query().add == naive_tree_dp(generated_id_stt));

    for(int q = 0; q < 500; ++q) {
        if(n == 1 || rng() % 2 == 0) {
            int v = rng() % n;
            vertex_value[v] = rng();
            stt.update_vertex(v);
        } else {
            int e = rng() % (n - 1);
            edge_value[e] = rng();
            stt.update_edge(e);
        }
        assert(stt.query().add == naive_tree_dp(stt));
    }
}

} // namespace

int main() {
    mt19937 rng(123456789);

    run_case({}, 1, 0, rng);

    // Path
    {
        int n = 100;
        vector<pair<int, int>> edges;
        for(int v = 1; v < n; ++v) edges.push_back({v - 1, v});
        run_case(edges, n, 37, rng);
    }

    // Star
    {
        int n = 100;
        vector<pair<int, int>> edges;
        for(int v = 1; v < n; ++v) edges.push_back({0, v});
        run_case(edges, n, 0, rng);
    }

    // Balanced binary tree
    {
        int n = 127;
        vector<pair<int, int>> edges;
        for(int v = 1; v < n; ++v) edges.push_back({(v - 1) / 2, v});
        run_case(edges, n, 12, rng);
    }

    // Random trees, random roots, and shuffled original edge ids.
    for(int tc = 0; tc < 200; ++tc) {
        int n = 1 + rng() % 200;
        vector<pair<int, int>> edges;
        for(int v = 1; v < n; ++v) edges.push_back({(int)(rng() % v), v});
        run_case(edges, n, rng() % n, rng);
    }

    cout << "ok\n";
}
