//Exact sequence invariant under translation, rotation and positive scaling.
template<typename T = int32_t, typename T2 = int64_t, typename T4 = __int128_t>
auto canonical_sequence(const vector<pair<T, T>>& pts) {
    static_assert(is_integral_v<T> && is_signed_v<T>);
    static_assert(is_integral_v<T2> && is_signed_v<T2>);
    static_assert(is_same_v<T4, __int128_t> || (is_integral_v<T4> && is_signed_v<T4>));
    static_assert(sizeof(T) * 2 == sizeof(T2));
    static_assert(sizeof(T) * 4 == sizeof(T4));
    struct Vec {T2 x, y;};
    using Token = array<T4, 3>;
    auto cross = [](const Vec& a, const Vec& b) {return T4(a.x) * b.y - T4(a.y) * b.x;};
    auto dot = [](const Vec& a, const Vec& b) {return T4(a.x) * b.x + T4(a.y) * b.y;};
    auto len2 = [&](const Vec& a) {return dot(a, a);};
    auto half = [](const Vec& a) {return (a.y > 0 || (a.y == 0 && a.x >= 0)) ? 0 : 1;};
    auto gcd = []<typename U>(U a, U b) {a = a < 0 ? -a : a; b = b < 0 ? -b : b; while (a && b) a %= b, swap(a, b); return a + b;};
    assert(pts.size() <= size_t(numeric_limits<T>::max()));
    int n = pts.size();
    T2 sx = 0, sy = 0, zc = 0;
    T4 rg = 0;
    for (auto [x, y] : pts) sx += x, sy += y;
    vector<Vec> v; v.reserve(n);
    for (auto [x, y] : pts) {
        Vec cur{T2(T2(n) * x - sx), T2(T2(n) * y - sy)};
        if (T4 r2 = len2(cur); r2) v.push_back(cur), rg = gcd(rg, r2);
        else ++zc;
    }
    sort(v.begin(), v.end(), [&](const Vec& l, const Vec& r) {
        if (int hl = half(l), hr = half(r); hl != hr) return hl < hr;
        T4 cr = cross(l, r);
        return cr ? cr > 0 : len2(l) < len2(r);
    });
    size_t g = v.size();
    vector<Token> tokens(g);
    for (size_t i = 0; i < g; ++i) {
        const auto& a = v[i];
        const auto& b = v[(i + 1) % g];
        T4 d = dot(a, b), c = cross(a, b), t = gcd(d, c);
        tokens[i] = {len2(a) / rg, d / t, c / t};
    }
    auto leastRotation = [&]() -> size_t {
        if (g <= 1) return 0;
        size_t i = 0, j = 1, k = 0;
        while (max({i, j, k}) < g) {
            const Token& a = tokens[(i + k) % g];
            const Token& b = tokens[(j + k) % g];
            if (a == b) ++k;
            else if (a < b) j += k + 1, j += i == j, k = 0;
            else i += k + 1, i += i == j, k = 0;
        }
        return min(i, j);
    };
    rotate(tokens.begin(), tokens.begin() + leastRotation(), tokens.end());
    return pair{zc, move(tokens)};
}

template<typename T = int32_t, typename T2 = int64_t, typename T4 = __int128_t>
uint64_t canonical(const vector<pair<T, T>>& pts) {
    auto [zc, tokens] = canonical_sequence<T, T2, T4>(pts);
    uint64_t P = 666667, pw = P * P;
    uint64_t hash = zc + tokens.size() * P;
    for (const auto& token : tokens) {
        for (T4 x : token) {
            hash += uint64_t(x) * pw; pw *= P;
            if constexpr (sizeof(T4) > 8) {
                hash += uint64_t(__uint128_t(x) >> 64) * pw; pw *= P;
            }
        }
    }
    return hash;
}
