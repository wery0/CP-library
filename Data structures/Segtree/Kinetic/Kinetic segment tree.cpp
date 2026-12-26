template<typename X, typename Y>
class kinetic_segtree {

    static constexpr X inf_x = numeric_limits<X>::max();
    using W = conditional_t<is_integral_v<X> && is_integral_v<Y>, __int128_t, long double>;

    using R = typename conditional<
        is_integral<X>::value && is_integral<Y>::value,
        typename conditional<(sizeof(X) > sizeof(Y)), X, Y>::type,
        typename conditional<
            is_floating_point<X>::value && is_floating_point<Y>::value,
            typename conditional<(sizeof(X) > sizeof(Y)), X, Y>::type,
            typename conditional<is_floating_point<X>::value, X, Y>::type
        >::type
    >::type;

    template<typename T>
    static T ceil_div(T x, T y) {
        if (y < 0) y = -y, x = -x;
        return x > 0 ? (x - 1) / y + 1 : x / y;
    }

    struct func {
        Y k, b;

        func() = default;
        template<typename U> func(U k, U b): k(k), b(b) {}
        template<typename U> func(pair<U, U> p): k(p.first), b(p.second) {}

        W eval(X x) const {
            return W(k) * x + b;
        }

        X intersect(const func& rhs) const {
            if (k == rhs.k) return inf_x;
            W num = W(rhs.b) - b, den = W(k) - rhs.k;
            W x;
            if constexpr (is_integral_v<X> && is_integral_v<Y>) x = ceil_div(num, den);
            else if constexpr (is_integral_v<X>) x = ceil(num / den);
            else x = num / den;
            if (x >= inf_x) return inf_x;
            if (x <= numeric_limits<X>::lowest()) return numeric_limits<X>::lowest();
            return X(x);
        }
    };

    size_t n, U;
    vector<X> cx;
    vector<func> bf;
    X temp;

    X calc_next_change(const func& l, const func& r, X cur_x) {
        X x = l.intersect(r);
        return x >= cur_x ? x : inf_x;
    }

    void upd(size_t v) {
        cx[v] = min({cx[v << 1], cx[v << 1 | 1], calc_next_change(bf[v << 1], bf[v << 1 | 1], temp)});
        bf[v] = bf[v << 1].eval(temp) < bf[v << 1 | 1].eval(temp) ? bf[v << 1] : bf[v << 1 | 1];
    }

    void go(size_t v) {
        if (v >= U) return;
        if (cx[v] > temp) return;
        go(v << 1);
        go(v << 1 | 1);
        upd(v);
    }

    W seg_min_(size_t ql, size_t qr, size_t l, size_t r, size_t v) {
        if (qr < l || r < ql) return numeric_limits<W>::max();
        if (ql <= l && r <= qr) {
            return bf[v].eval(temp);
        }
        size_t md = (l + r) >> 1;
        W lf = seg_min_(ql, qr, l, md, v << 1);
        W rg = seg_min_(ql, qr, md + 1, r, v << 1 | 1);
        return min(lf, rg);
    }

public:
    kinetic_segtree() = default;

    template<typename I>
    kinetic_segtree(I first, I last, X init_temp): n(std::distance(first, last)), U(n & (n - 1) ? 2 << __lg(n) : n), temp(init_temp) {
        if (!n) return;
        cx.resize(U * 2, inf_x);
        bf.resize(U * 2);
        copy(first, last, bf.begin() + U);
        for (size_t v = U; --v;) upd(v);
    }

    void heaten(X new_x) {
        assert(new_x >= temp);
        temp = new_x;
        go(1);
    }

    R seg_min(size_t l, size_t r) {
        assert(l <= r && r < n);
        return seg_min_(l, r, 0, U - 1, 1);
    }

    void point_update(size_t i, const func& nf) {
        assert(i < n);
        bf[i += U] = nf;
        for (i >>= 1; i; i >>= 1) upd(i);
    }
};
