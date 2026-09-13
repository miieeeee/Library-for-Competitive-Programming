#pragma once

#include "Math/Prime/fast_factorize.hpp"
#include "Math/Modint/MontgomeryModint64.hpp"

long long primitive_root(long long p) {
    if(p == 2) return 1;
    auto pf = fast_factorize(p-1);
    MontgomeryModInt64::set_mod(p);
    MontgomeryModInt64 r = 1;
    while(1) {
        bool ok = true;
        for(auto [q, c] : pf) {
            if(r.pow((p-1)/q) == 1) {
                ok = false;
                break;
            }
        }
        if(ok) break;
        r += 1;
    }

    return r.val();
}