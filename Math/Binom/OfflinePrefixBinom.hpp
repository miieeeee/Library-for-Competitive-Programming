#pragma once

#include "Algorithm/Mo/Mo.hpp"

template <typename T, typename Binom>
std::vector<T> prefix_binom(int n, const std::vector<std::pair<int, int>> &ps, Binom &binom) {
    int q = ps.size();
    Mo mo(n, q);
    for(auto [m, r] : ps) mo.insert(r, m);
    std::vector<T> ret(q);
    T cur = 0;
    int m = 0, r = 0;
    T inv2 = T(1)/T(2);
    auto add_l = [&](int) { cur -= binom.C(m, --r); };
    auto add_r = [&](int) { cur = 2*cur - binom.C(m++, r-1); };
    auto del_l = [&](int) { cur += binom.C(m, r++); };
    auto del_r = [&](int) { cur = (cur + binom.C(--m, r-1))*inv2; };
    auto query = [&](int i) { ret[i] = cur; };
    mo.run(add_l, add_r, del_l, del_r, query);
    
    return ret;
}