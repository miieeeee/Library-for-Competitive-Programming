#pragma once

#include <vector>
#include <numeric>
#include <algorithm>

/// require: ラミナーの半開区間集合 a.
///
/// return: 与えた区間列の index を頂点 id とする木. 根->葉の方向の辺のみの隣接リスト
///
/// time: O(|a|log|a|)
template<typename T> 
std::vector<std::vector<int>> laminar_interval_tree(const std::vector<std::pair<T, T>>& a) {
	int n = a.size();
	std::vector<int> ord(n);
	std::iota(ord.begin(), ord.end(), 0);
	std::sort(ord.begin(), ord.end(), [&](int i, int j) {
		if(a[i].first != a[j].first) return a[i].first < a[j].first;
		return a[i].second > a[j].second;
	});
	std::vector<std::vector<int>> g(n);
	std::vector<int> st;
	for(int i=0; i<n; i++) {
		while(!st.empty() && a[st.back()].second <= a[ord[i]].first) {
			st.pop_back();
		}
		if(!st.empty()) g[st.back()].push_back(ord[i]);
		st.push_back(ord[i]);
	}

	return g;
}

