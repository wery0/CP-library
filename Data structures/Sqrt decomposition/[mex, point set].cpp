class MexSqrtArray {
    int n = 0;
    int VN = 0;
    int L = 0;       // value block size
    int T = 0;       // position block size
    int layers = 0;
    int vblocks = 0;

    vector<int> arr, last; // last[i] is the previous occurrence of arr[i], or -1.
    vector<set<int>> pos_by_val;
    vector<vector<int>> a; // a[k][v] = rightmost pos of v in prefix (k+1)*T, or -1
    vector<vector<int>> m; // m[k][b] = argmin value in block b by a[k][value]

    void recompute_m_block(int k, int b) {
        int start = b * L;
        int end = min(VN, (b + 1) * L);
        if (start >= VN) {
            m[k][b] = VN - 1;
            return;
        }
        int best = start;
        for (int v = start; v < end; ++v)
            if (a[k][v] < a[k][best])
                best = v;
        m[k][b] = best;
    }

    void build_layer(int k) {
        int R = (k + 1) * T;
        for (int i = 0; i < R && i < n; ++i) {
            int v = arr[i];
            if (0 <= v && v < VN)
                a[k][v] = i;
        }
        for (int b = 0; b < vblocks; ++b)
            recompute_m_block(k, b);
    }

public:
    //O(n * layers) time and space.
    explicit MexSqrtArray(const vector<int>& initial) {
        arr = initial;
        n = (int)arr.size();
        VN = n + 1;

        L = max(1, (int)sqrt((long double)VN));
        T = max(1, (int)sqrt((long double)n * (long double)L));

        layers = (n + T - 1) / T;
        vblocks = (VN + L - 1) / L;

        last.assign(n, -1);
        pos_by_val.resize(VN);

        for (int i = 0; i < n; ++i) {
            int v = arr[i];
            if (0 <= v && v < VN) {
                if (!pos_by_val[v].empty()) last[i] = *pos_by_val[v].rbegin();
                pos_by_val[v].insert(pos_by_val[v].end(), i);
            }
        }

        a.assign(layers, vector<int>(VN, -1));
        m.assign(layers, vector<int>(vblocks, 0));
        for (int k = 0; k < layers; ++k)
            build_layer(k);
    }

    //O(layers * L + log n)
    void point_update(int pos, int x) {
        int oldv = arr[pos];
        if (oldv == x)
            return;

        if (0 <= oldv && oldv < VN) {
            int b = oldv / L;
            for (int k = 0; k < layers; ++k) {
                int R = (k + 1) * T;
                if (pos < R && a[k][oldv] == pos) {
                    a[k][oldv] = last[pos];
                    recompute_m_block(k, b);
                }
            }
            auto it = pos_by_val[oldv].erase(pos_by_val[oldv].find(pos));
            if (it != pos_by_val[oldv].end())
                last[*it] = last[pos];
        }

        arr[pos] = x;
        if (0 <= x && x < VN) {
            auto it = pos_by_val[x].insert(pos).first;
            int b = x / L;
            for (int k = 0; k < layers; ++k) {
                int R = (k + 1) * T;
                if (pos < R && a[k][x] < pos) {
                    a[k][x] = pos;
                    recompute_m_block(k, b);
                }
            }

            last[pos] = it == pos_by_val[x].begin() ? -1 : *prev(it);
            if (++it != pos_by_val[x].end())
                last[*it] = pos;
        } else {
            last[pos] = -1;
        }
    }

    //O(T + VN/L + L)
    int seg_mex(int l0, int r1) {
        ++r1;
        int ans = r1;
        const int nsqrt = (r1 - 1) / T;

        for (int i = min(n - 1, (nsqrt + 1) * T - 1); i >= r1; --i)
            if (last[i] < l0 && 0 <= arr[i] && arr[i] < ans)
                ans = arr[i];

        int nblock = 0;
        while (nblock < vblocks && a[nsqrt][m[nsqrt][nblock]] >= l0)
            ++nblock;
        for (int i = nblock * L; i < (nblock + 1) * L && i < VN; ++i)
            if (a[nsqrt][i] < l0 && i < ans)
                ans = i;
        return ans;
    }
};
