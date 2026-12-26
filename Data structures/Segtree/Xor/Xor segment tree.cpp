template<typename T>
class xor_segment_tree {
    int n, N;
    vector<vector<T>> ST;
    function<T(T, T)> f;
    T E;

    T go(int L, int R, int x, int i, int l, int r) {
        if (r <= L || R <= l) return E;
        if (L <= l && r <= R) return ST[i][x];
        int p = (r - l) / 2;
        int m = l + (r - l) / 2;
        if ((x & p) == 0) {
            T resL = go(L, R, x, i * 2 + 1, l, m);
            T resR = go(L, R, x, i * 2 + 2, m, r);
            return f(resL, resR);
        } else {
            T resL = R >= m ? go(max(L, m) - p, R - p, x ^ p, i * 2 + 1, l, m) : E;
            T resR = L < m ? go(L + p, min(R, m) + p, x ^ p, i * 2 + 2, m, r) : E;
            return f(resR, resL);
        }
    }

public:
    //<O(nlog(n)), O(nlog(n))>
    xor_segment_tree(const vector<T>& m, function<T(T, T)> f, T E): n(m.size()), N(n <= 1 ? 1 : 2 << __lg(n - 1)), ST(N * 2 - 1), f(f), E(E) {
        for (int i = 0; i < N; ++i) ST[N - 1 + i] = {i < n ? m[i] : E};
        for (int i = N - 2; i >= 0; --i) {
            int cnt = ST[i * 2 + 1].size();
            ST[i].reserve(2 * cnt);
            for (int j = 0; j < cnt; ++j) ST[i].push_back(f(ST[i * 2 + 1][j], ST[i * 2 + 2][j]));
            for (int j = 0; j < cnt; ++j) ST[i].push_back(f(ST[i * 2 + 2][j], ST[i * 2 + 1][j]));
        }
    }

    //O(log(n)), indices i ^ x in [n, N) contribute E.
    T seg_query(int l, int r, int x) {
        assert(0 <= l && l <= r && r < n && 0 <= x && x < N);
        return go(l, r + 1, x, 0, 0, N);
    }
};
