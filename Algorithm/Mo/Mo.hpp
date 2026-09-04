#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

struct Mo {
    int width, order;
    std::vector<int> left, right;

    Mo(int n, int q) {
        width = std::max<int>(1, 1.0 * n / std::max<double>(1.0, std::sqrt(q * 2.0 / 3.0)));
    }
    Mo(int width): width(width) {}

    void insert(int l, int r) {
        left.emplace_back(l);
        right.emplace_back(r);
    }

    void run(const auto &add_l, const auto &add_r, const auto &del_l, const auto &del_r, const auto &query) {
        int n = left.size();
        std::vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int i, int j) {
            int bi = left[i]/width, bj = left[j]/width;
            if(bi != bj) return bi < bj;
            if(bi&1) return right[i] < right[j];
            return right[i] > right[j];
        });

        int cl = 0, cr = 0;

        for(auto id : ord) {
            while(cl > left[id]) add_l(--cl);
            while(cl < left[id]) del_l(cl++);
            while(cr < right[id]) add_r(cr++);
            while(cr > right[id]) del_r(--cr);
            query(id);
        }
    }
};