#pragma once

template <typename T>
int stirling2_parity(T n, T k) {
	if(k == 0) return n==0;
	if(n < k) return 0;
	return ((n-k)&((k-1)>>1))==0;
}
