#pragma once

#include <vector>
#include <numeric>
#include <algorithm>
#include <iterator>

#include "Math/Prime/miller_rabin.hpp"
#include "Math/Modint/MontgomeryModint64.hpp"
#include "Misc/Random.hpp"

namespace internal {
    template<typename mint, typename T>
    T pollard_rho(T n) {
        static Random rng;
        if(~n&1) return 2;
        if(miller_rabin(n)) return n;
        mint::set_mod(n);
        long long c;
        auto f = [&](mint x) -> mint { return x*x+c; };
        while(1) {
            c = rng.uniform(1, n);
            mint x = rng.uniform(0, n);
            mint y = x;
            T g = 1;
            while(g == 1) {
                x = f(x);
                y = f(f(y));
                const T xv = static_cast<T>(x.val());
                const T yv = static_cast<T>(y.val());
                const T diff = xv > yv ? xv - yv : yv - xv;
                g = std::gcd(diff, n);
            }
            if(g == n) continue;
            return g;
        }
    }
    
    std::vector<long long> factorize(long long n) {
        if(n == 1) return {};
        long long p = pollard_rho<MontgomeryModInt64, long long>(n);
        if(p == n) return {n};
        auto l = factorize(p);
        auto r = factorize(n/p);
        std::copy(r.begin(), r.end(), std::back_inserter(l));
        return l;
    }
}

std::vector<std::pair<long long, int>> fast_factorize(long long n) {
    auto factors = internal::factorize(n);
    std::sort(factors.begin(), factors.end());
    std::vector<std::pair<long long, int>> ret;
    for(auto p : factors) {
        if(ret.empty() || ret.back().first != p) ret.push_back({p, 0});
        ret.back().second++;
    }
    
    return ret;
}

