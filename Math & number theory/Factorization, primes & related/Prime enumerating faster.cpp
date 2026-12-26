//Calls function f() for each prime in range [L, R]
//<O(sqrt(R)loglog(sqrt(R)) + (R - L)loglog(R)), O(sqrt(R))> with a good constant
void enumerate_primes(uint64_t l, uint64_t r, auto f) {
    if (r < 2 || l > r) return;
    const uint64_t lo_u = max<uint64_t>(l, 2ull);
    static constexpr uint32_t blk = 30030 * 64;
    static constexpr uint32_t bn = blk / 128;
    static constexpr size_t sieve_b_words = 40500;
    #define get(B, x) ((B)[(x) >> 6] & (1ull << ((x) & 63)))
    #define add(B, x) ((B)[(x) >> 6] |= (1ull << ((x) & 63)))
    vector<uint64_t> b(sieve_b_words), tmp(bn);
    uint64_t* pb = b.data();
    uint64_t* ptmp = tmp.data();
    vector<uint32_t> p = {0}, stk;
    auto sieve_one_block = [&](uint64_t sL, uint64_t sR) {
        memcpy(pb, ptmp, bn * sizeof(uint64_t));
        uint32_t j;
        uint64_t st1, st7, st11, st13, st17, st19, st23, st29, mn;
        for (j = 7; j < (uint32_t)p.size() && 1ull * p[j] * p[j] <= sR; ++j) {
            if (1ull * p[j] * p.back() >= sR && __uint128_t(p[j]) * p[j] * p[j] > sR) {
                if (stk.size() <= j) stk.resize(j + 1);
                if (!stk[j]) stk[j] = j;
                if (stk[j] < p.size() && 1ull * p[j] * p[stk[j]] < sL)
                    stk[j] = lower_bound(p.begin() + stk[j], p.end(), (sL - 1) / p[j] + 1) - p.begin();
                for (; stk[j] < (uint32_t)p.size() && 1ull * p[j] * p[stk[j]] <= sR; ++stk[j]) {
                    add(pb, (1ull * p[j] * p[stk[j]] - sL) >> 1);
                }
                continue;
            }
            const uint32_t w = p[j];
            const uint64_t stu = max<uint64_t>(w, (sL - 1) / w + 1);
            if (w > (sieve_b_words * 128 - blk) / 60) {
                for (uint64_t t = (stu | 1) * w - sL; t <= sR - sL; t += 2ull * w)
                    add(pb, t >> 1);
                continue;
            }
            const uint32_t w30 = w * 30;
            st1 = ((stu - 1 + 29) / 30) * 30 + 1;
            st7 = ((stu - 7 + 29) / 30) * 30 + 7;
            st11 = ((stu - 11 + 29) / 30) * 30 + 11;
            st13 = ((stu - 13 + 29) / 30) * 30 + 13;
            st17 = ((stu - 17 + 29) / 30) * 30 + 17;
            st19 = ((stu - 19 + 29) / 30) * 30 + 19;
            st23 = ((stu - 23 + 29) / 30) * 30 + 23;
            st29 = ((stu - 29 + 29) / 30) * 30 + 29;
            st1 = st1 * w - sL;
            st7 = st7 * w - sL;
            st11 = st11 * w - sL;
            st13 = st13 * w - sL;
            st17 = st17 * w - sL;
            st19 = st19 * w - sL;
            st23 = st23 * w - sL;
            st29 = st29 * w - sL;
            mn = min(min(min(st1, st7), min(st11, st13)), min(min(st17, st19), min(st23, st29)));
            while (mn < blk) {
#define ADD(B, x) add((B), (x) >> 1), add((B), ((x) + w30) >> 1), (x) += (w30 * 2)
                ADD(pb, st1);
                ADD(pb, st7);
                ADD(pb, st11);
                ADD(pb, st13);
                ADD(pb, st17);
                ADD(pb, st19);
                ADD(pb, st23);
                ADD(pb, st29);
#undef ADD
                mn += w30 * 2;
            }
        }
    };
    auto extend_primes_upto = [&](uint64_t lim_u) {
        if (lim_u <= blk) return;
        uint64_t L = blk + 1;
        while (L <= lim_u) {
            const uint64_t R = min(L + blk - 1, lim_u);
            sieve_one_block(L, R);
            for (uint32_t j = 0; j < bn; ++j) {
                uint64_t t1 = ~b[j];
                while (t1) {
                    uint32_t c = (uint32_t)__builtin_ctzll(t1);
                    uint64_t vu = L + ((uint64_t)j << 7) + (uint64_t)(c << 1);
                    if (vu <= R) p.push_back((uint32_t)vu);
                    t1 &= t1 - 1;
                }
            }
            L = R + 1;
        }
    };
    uint32_t i, j;
    uint32_t v[] = {3, 5, 7, 11, 13};
    p.push_back(2);
    for (uint32_t I = 0; I < 5; ++I) {
        i = v[I];
        p.push_back(i);
        for (j = i; j <= blk; j += i * 2) {
            add(ptmp, (j - 1) >> 1);
            add(pb, (j - 1) >> 1);
        }
    }
    for (i = 3; i <= blk; i += 2) {
        if (!get(pb, (i - 1) >> 1)) {
            p.push_back(i);
            if (i <= blk / i) for (j = i * i; j <= blk; j += i * 2) add(pb, (j - 1) >> 1);
        }
    }
    uint64_t lim_u = max<uint64_t>(blk, sqrtl(r));
    if (lim_u > blk && lim_u > r / lim_u) --lim_u;
    extend_primes_upto(lim_u);
    for (size_t idx = 1; idx < p.size() && (uint64_t)p[idx] <= r; ++idx) {
        const uint64_t pr = p[idx];
        if (pr >= lo_u) f(pr);
    }
    if (r <= lim_u) return;
    for (uint64_t bi = max(lo_u - 1, lim_u) / blk; bi <= (r - 1) / blk; ++bi) {
        const uint64_t seg_l = bi * blk + 1;
        const uint64_t seg_r = seg_l + min<uint64_t>(blk - 1, r - seg_l);
        sieve_one_block(seg_l, seg_r);
        for (j = 0; j < bn && (uint64_t(j) << 7) <= seg_r - seg_l; ++j) {
            uint64_t t1 = ~b[j];
            while (t1) {
                const uint64_t offset = (__builtin_ctzll(t1) << 1) | (uint64_t(j) << 7);
                if (offset > seg_r - seg_l) break;
                const uint64_t kk = seg_l + offset;
                if (kk > lim_u && kk >= lo_u) f(kk);
                t1 &= t1 - 1;
            }
        }
    }
#undef get
#undef add
}
