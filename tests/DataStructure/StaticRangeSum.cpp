#include <bits/stdc++.h>
#include "DataStructure/SparseTable/DisjointSparseTable.hpp"
using namespace std;
using ll = long long;

ll op(ll a, ll b) {
    return a + b;
}
ll e() {
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    DisjointSparseTable<ll, op, e> st(n);
    for(int i=0; i<n; i++) {
        ll a;
        cin >> a;
        st.set(i, a);
    }
    st.build();

    while(q--) {
        int l, r;
        cin >> l >> r;
        cout << st.query(l, r) << "\n";
    }
}
