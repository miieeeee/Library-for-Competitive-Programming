#include "Math/Prime/fast_factorize.hpp"
#include "Misc/FastIO.hpp"
FastIO io;

int main() {
    int q;
    io.read(q);
    while(q--) {
        long long a;
        io.read(a);
        auto ret = fast_factorize(a);
        io.write<int>(ret.size(), ' ');
        for(auto x : ret) io.write<long long>(x, ' ');
        io.write("\n");
    }
} // https://judge.yosupo.jp/problem/factorize