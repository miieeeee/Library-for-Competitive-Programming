#include "Graph/Flow/MinCostFlow.hpp"

#include <iostream>
#include <vector>
using namespace std;

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, k;
	cin >> n >> k;
	const long long BIG = 1'000'000'001LL;
	int s = 2*n, t = s+1;
	MinCostFlow<int, long long> mcf(t+1);
	vector<vector<int>> edgeId(n, vector<int>(n));
	mcf.add_edge(s, t, 1LL*n*k, BIG);
	for(int i=0; i<n; i++) mcf.add_edge(s, i, k, 0);
	for(int i=0; i<n; i++) mcf.add_edge(n+i, t, k, 0);
	for(int i=0; i<n; i++) for(int j=0; j<n; j++) {
		long long a;
		cin >> a;
		edgeId[i][j] = mcf.add_edge(i, n+j, 1, BIG-a);
	}
	auto [flow, cost] = mcf.flow(s, t, 1LL*n*k);
	cout << flow*BIG-cost << '\n';
	for(int i=0; i<n; i++) {
		for(int j=0; j<n; j++)
			cout << (mcf.get_edge(edgeId[i][j]).flow == 1 ? 'X' : '.');
		cout << '\n';
	}
}
