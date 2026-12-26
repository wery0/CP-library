template<typename T, typename TN, typename TN2>
class linear_add_range_min {
    static constexpr T INF = numeric_limits<T>::max();
    struct point {
        int32_t x;
        TN y;
        static TN cross(const point& a, const point& b, const point& c) {
            return (b.y - a.y) * (c.x - a.x) - (c.y - a.y) * (b.x - a.x);
        }
    };
    struct node {
        point lbr, rbr;
        TN lza, lzb;
        node(int32_t x, T y): lbr{x, y}, rbr{x, y}, lza(0), lzb(0) {}
        node(): lza(0), lzb(0) {}
    };

    int32_t _n, log, size;
    vector<node> nd;
    vector<bool> correct;

    void all_apply(int32_t k, TN a, TN b) {
        nd[k].lbr.y += a * nd[k].lbr.x + b;
        nd[k].rbr.y += a * nd[k].rbr.x + b;
        if (k < size) nd[k].lza += a, nd[k].lzb += b;
    }

    void push(int32_t k) {
        all_apply(k * 2, nd[k].lza, nd[k].lzb);
        all_apply(k * 2 + 1, nd[k].lza, nd[k].lzb);
        nd[k].lza = nd[k].lzb = 0;
    }

    int32_t leftmost(int32_t k) {
        int32_t msb = __lg(k);
        return (k - (1 << msb)) << (log - msb);
    }

    void upd(int32_t k) {
        assert(k < size);
        int32_t l = k * 2;
        int32_t r = k * 2 + 1;
        push(k);
        if (!correct[l]) upd(l);
        if (!correct[r]) upd(r);
        int32_t splitx = leftmost(r);
        TN lza = 0, lzb = 0, lzA = 0, lzB = 0;
        point a = nd[l].lbr, b = nd[l].rbr, c = nd[r].lbr, d = nd[r].rbr;

#define movel(f)                                                                                                       \
    {                                                                                                                  \
        lza += nd[l].lza, lzb += nd[l].lzb;                                                                            \
        l = l * 2 + f;                                                                                                 \
        a = nd[l].lbr, b = nd[l].rbr;                                                                                  \
        a.y += lza * a.x + lzb;                                                                                        \
        b.y += lza * b.x + lzb;                                                                                        \
    }

#define mover(f)                                                                                                       \
    {                                                                                                                  \
        lzA += nd[r].lza, lzB += nd[r].lzb;                                                                            \
        r = r * 2 + f;                                                                                                 \
        c = nd[r].lbr, d = nd[r].rbr;                                                                                  \
        c.y += lzA * c.x + lzB;                                                                                        \
        d.y += lzA * d.x + lzB;                                                                                        \
    }

        while ((l < size) || (r < size)) {
            TN s1 = point::cross(a, b, c);
            if (l < size && s1 > 0) {
                movel(0);
            } else if (r < size && point::cross(b, c, d) > 0) {
                mover(1);
            } else if (l >= size) {
                mover(0);
            } else if (r >= size) {
                movel(1);
            } else {
                TN2 s2 = point::cross(b, a, d);
                if (s1 + s2 == 0 || TN2(s1) * (d.x - splitx) < s2 * (splitx - c.x)) {
                    movel(1);
                } else {
                    mover(0);
                }
            }
        }
        nd[k].lbr = a;
        nd[k].rbr = c;
        correct[k] = true;
#undef movel
#undef mover
    }

    T min_subtree(int32_t k, TN a = 0, TN b = 0) {
        if (!correct[k]) upd(k);
        while (k < size) {
            bool f = (nd[k].lbr.y - nd[k].rbr.y) > a * (nd[k].rbr.x - nd[k].lbr.x);
            a += nd[k].lza;
            b += nd[k].lzb;
            k = k * 2 + f;
        }
        return nd[k].lbr.y + a * nd[k].lbr.x + b;
    }

    T prod(int32_t l, int32_t r) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return INF;
        l += size, r += size;
        for (int32_t i = log; i >= 1; --i) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        T res = INF;
        while (l < r) {
            if (l & 1) res = min(res, min_subtree(l++));
            if (r & 1) res = min(res, min_subtree(--r));
            l >>= 1;
            r >>= 1;
        }
        return res;
    }

    void apply(int32_t l, int32_t r, TN a, TN b) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return;
        l += size, r += size;
        {
            int32_t l2 = l, r2 = r;
            while (l < r) {
                if (l & 1) all_apply(l++, a, b);
                if (r & 1) all_apply(--r, a, b);
                l >>= 1;
                r >>= 1;
            }
            l = l2;
            r = r2;
        }
        for (int32_t i = 1; i <= log; ++i) {
            if (((l >> i) << i) != l) correct[l >> i] = false;
            if (((r >> i) << i) != r) correct[(r - 1) >> i] = false;
        }
    }

public:
    linear_add_range_min() = default;
    linear_add_range_min(int32_t n): linear_add_range_min(vector<T>(n, 0)) {}
    template<typename U> linear_add_range_min(const vector<U>& v): _n(v.size()), log(_n & (_n - 1) ? __lg(_n) + 1 : __lg(_n + 1)), size(1 << log), nd(size * 2), correct(size * 2, true) {
        for (int32_t i = 0; i < size; ++i) nd[size + i] = node(i, (i < _n ? v[i] : 0));
        for (int32_t i = size - 1; i >= 1; --i) upd(i);
    }

    //a[l] += b, a[l + 1] += k + b, ..., a[r] += (r - l) * k + b
    void seg_add_progression(int32_t l, int32_t r, T k, T b) {
        apply(l, r + 1, k, TN(b) - l * TN(k));
    }

    T seg_min(int32_t l, int32_t r) {
        return prod(l, r + 1);
    }
};
