#pragma once

#include <vector>
#include <bit>

template<typename T, T (*op)(T, T), T (*e)()>
struct DisjointSparseTable {
	int n;
	int LOG;
	std::vector<std::vector<T>> data;
	DisjointSparseTable() {}
	DisjointSparseTable(int n): n(n) {
		LOG = std::bit_width((unsigned int)n);
		data.resize(n, std::vector<T>(LOG));
	}

	void set(int i, T x) {
		data[i][0] = x;
	}

	void build() {
		for(int i=1; i<LOG; i++) {
			for(int j=1<<i; j<n; j+=1<<(i+1)) { // [j-2^i, j), [j, j+2^i)
				// left
				T cur = e();
				for(int l=j-1; l>=j-(1<<i); l--) {
					cur = op(data[l][0], cur);
					data[l][i] = cur;
				}
				// right
				cur = e();
				for(int r=j; r<std::min(n, j+(1<<i)); r++) {
					cur = op(cur, data[r][0]);
					data[r][i] = cur;
				}
			}
		}
	}

	T query(int l, int r) {
		if(l == r) return e();
		if(r-l == 1) return data[l][0];
		int bit = std::bit_width((unsigned int)l^(r-1))-1;
		return op(data[l][bit], data[r-1][bit]);
	}
};
