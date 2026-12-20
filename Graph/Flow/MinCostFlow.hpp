#pragma once

#include <limits>
#include <queue>
#include <vector>
#include <cassert>

template <typename Cap, typename Cost>
struct MinCostFlow {
	struct EdgeInfo {
		int from, to;
		Cap cap, flow;
		Cost cost;
	};
	MinCostFlow(int n): n(n), _g(n), _potential(n, 0) {}

	/// 辺を追加. 辺 id を return
	int add_edge(int from, int to, Cap cap, Cost cost) {
		assert(0 <= from && from < n);
		assert(0 <= to && to < n);
		assert(cap >= 0);
		int id = _pos.size();
		_pos.emplace_back(from, int(_g[from].size()));
		_g[from].emplace_back(to, int(_g[to].size()) + (from == to), cap, cost);
		_g[to].emplace_back(from, int(_g[from].size()-1), 0, -cost);
		return id;
	}

	/// add_edge で返ってくる id を用いて, その辺を取得
	EdgeInfo get_edge(int id) const {
		auto [v, idx] = _pos[id];
		auto edge = _g[v][idx];
		auto edge_rev = _g[edge.to][edge.rev];
		return EdgeInfo {
			v, edge.to,
			edge.cap + edge_rev.cap, edge_rev.cap,
			edge.cost
		};
	}

	/// 全辺取得
	std::vector<EdgeInfo> edges() const {
		std::vector<EdgeInfo> ret(_pos.size());
		for(int i=0; i<int(_pos.size()); i++) {
			ret[i] = get_edge(i);
		}
		return ret;
	}

	std::pair<Cap, Cost> flow(int s, int t, Cap lim=std::numeric_limits<Cap>::max()) {
		return slope(s, t, lim).back();
	}

	/// 負辺がある際にポテンシャルの初期化をする
	/// 負閉路なしを要求
	void init_bellman_ford() {
		std::fill(_potential.begin(), _potential.end(), 0);
		for(int i=0; i<n; i++) {
			bool upd = false;
			for(int v=0; v<n; v++) {
				for(const auto &e : _g[v]) {
					if(e.cap == 0) continue;
					Cost np = _potential[v] + e.cost;
					if(_potential[e.to] > np) {
						_potential[e.to] = np;
						upd = true;
					}
				}
			}
			if(!upd) break;
			assert(i != n-1);
		}
	}

	/// 負辺があるDAG 上でポテンシャルの初期化をする
	/// 一度フローを流した後は再実行不可(逆辺ができてDAG が保証されないため)
	void init_dag() { 
		std::fill(_potential.begin(), _potential.end(), 0);
		auto tord = tsort();
		for(int v : tord) {
			for(const auto &e : _g[v]) {
				if(e.cap == 0) continue;
				Cost np = _potential[v] + e.cost;
				_potential[e.to] = std::min(_potential[e.to], np);
			}
		}
	}

	std::vector<std::pair<Cap, Cost>> slope(int s, int t, Cap lim=std::numeric_limits<Cap>::max()) {
		assert(0 <= s && s < n);
		assert(0 <= t && t < n);
		assert(s != t);
		assert(lim >= 0);
		std::vector<std::pair<Cap, Cost>> ret(1, {0, 0});
		struct S {
			Cost cost;
			int v;
			bool operator<(const S &a) const { return cost > a.cost; }
		};
		std::vector<Cost> dist(n);
		std::vector<int> pv(n), pe(n);
		Cap flow = 0;
		Cost cost = 0, prev_w = 0;
		while(flow < lim) {
			dist.assign(n, cost_infty);
			std::priority_queue<S> que;
			que.emplace(0, s);
			dist[s] = 0;
			while(!que.empty()) {
				auto [d, v] = que.top();
				que.pop();
				if(dist[v] < d) continue;
				if(v == t) break;
				for(int i=0; i<int(_g[v].size()); i++) {
					auto edge = _g[v][i];
					if(edge.cap == 0) continue;
					Cost ncost = dist[v] + edge.cost + _potential[v] - _potential[edge.to];
					if(dist[edge.to] > ncost) {
						dist[edge.to] = ncost;
						pv[edge.to] = v;
						pe[edge.to] = i;
						que.emplace(ncost, edge.to);
					}
				}
			}
			if(dist[t] == cost_infty) break;
			for(int v=0; v<n; v++) _potential[v] += std::min(dist[v], dist[t]);
			Cap add = lim - flow;
			for(int v=t; v!=s; v=pv[v]) {
				add = std::min(add, _g[pv[v]][pe[v]].cap);
			}
			for(int v=t; v!=s; v=pv[v]) {
				auto &e = _g[pv[v]][pe[v]];
				e.cap -= add;
				_g[v][e.rev].cap += add;
			}
			Cost w = _potential[t] - _potential[s];
			flow += add;
			cost += Cost(add)*w;
			if(ret.size() > 1 && prev_w == w) ret.pop_back();
			ret.emplace_back(flow, cost);
			prev_w = w;
		}

		return ret;
	}
private:
	struct Edge {
		int to, rev;
		Cap cap;
		Cost cost;
	};
	int n;
	std::vector<std::vector<Edge>> _g;
	std::vector<std::pair<int, int>> _pos;
	std::vector<Cost> _potential;
	static constexpr Cap cap_infty = std::numeric_limits<Cap>::max();
	static constexpr Cost cost_infty = std::numeric_limits<Cost>::max();
	std::vector<int> tsort() {
		std::vector<int> ret;
		std::vector<int> in(n, 0);
		for(int v=0; v<n; v++) {
			for(const auto &e : _g[v]) if(e.cap > 0) {
				in[e.to]++;
			}
		}
		for(int v=0; v<n; v++) if(in[v] == 0) ret.push_back(v);

		for(int i=0; i<int(ret.size()); i++) {
			int v = ret[i];
			for(const auto &e : _g[v]) if(e.cap > 0) {
				in[e.to]--;
				if(in[e.to] == 0) {
					ret.push_back(e.to);
				}
			}
		}

		assert(int(ret.size()) == n);
		return ret;
	}
};
