#include "Math/Prime/primitive_root.hpp"
#include "Misc/FastIO.hpp"
FastIO io;

int main() {
    int q;
    io.read(q);
    while(q--) {
        long long p;
        io.read(p);
        io.write(primitive_root(p), '\n');
    }
} // https://judge.yosupo.jp/problem/primitive_root