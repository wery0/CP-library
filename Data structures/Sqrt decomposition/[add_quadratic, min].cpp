template<typename T, typename TW = conditional_t<is_floating_point_v<T>, long double, __int128_t>>
class quadratic_add_range_min {
    static constexpr T INF = numeric_limits<T>::max();

    int32_t _n = 0;
    int32_t block_size = 1;
    int32_t block_count = 0;

    vector<T> val;
    vector<int32_t> bl, br;
    vector<TW> lza, lzb, lzc;
    vector<T> mn;
    vector<char> dirty;

    T eval(int32_t block, int32_t x) const {
        return static_cast<T>(TW(val[x]) + lza[block] * TW(x) * TW(x) + lzb[block] * TW(x) + lzc[block]);
    }

    void rebuild(int32_t block) {
        T cur = INF;
        for (int32_t i = bl[block]; i < br[block]; ++i) {
            cur = min(cur, eval(block, i));
        }
        mn[block] = cur;
        dirty[block] = false;
    }

    void ensure_min(int32_t block) {
        if (dirty[block]) rebuild(block);
    }

    void push(int32_t block) {
        if (lza[block] == 0 && lzb[block] == 0 && lzc[block] == 0) return;
        for (int32_t i = bl[block]; i < br[block]; ++i) {
            val[i] = eval(block, i);
        }
        lza[block] = lzb[block] = lzc[block] = 0;
    }

    void apply_whole_block(int32_t block, TW a, TW b, TW c) {
        lza[block] += a;
        lzb[block] += b;
        lzc[block] += c;
        if (a || b) dirty[block] = true;
        else if (!dirty[block]) mn[block] += c;
    }

    void apply_part_block(int32_t block, int32_t l, int32_t r, TW a, TW b, TW c) {
        push(block);
        for (int32_t i = l; i < r; ++i) {
            val[i] = static_cast<T>(TW(val[i]) + a * TW(i) * TW(i) + b * TW(i) + c);
        }
        rebuild(block);
    }

public:
    quadratic_add_range_min() = default;

    quadratic_add_range_min(int32_t n): quadratic_add_range_min(vector<T>(n, 0)) {}

    template<typename U>
    quadratic_add_range_min(const vector<U>& v): _n(static_cast<int32_t>(v.size())), val(_n) {
        for (int32_t i = 0; i < _n; ++i) val[i] = static_cast<T>(v[i]);

        block_size = max<int32_t>(1, static_cast<int32_t>(sqrt(max<int32_t>(1, _n))) + 1);
        block_count = (_n + block_size - 1) / block_size;

        bl.resize(block_count);
        br.resize(block_count);
        lza.assign(block_count, TW(0));
        lzb.assign(block_count, TW(0));
        lzc.assign(block_count, TW(0));
        mn.assign(block_count, INF);
        dirty.assign(block_count, false);

        for (int32_t block = 0; block < block_count; ++block) {
            bl[block] = block * block_size;
            br[block] = min(_n, bl[block] + block_size);
            rebuild(block);
        }
    }

    //val[i] += a*(i-l)^2 + b*(i-l) + c for l <= i <= r. O(sqrt(n)).
    void seg_add_quadratic(int32_t l, int32_t r, T a, T b, T c) {
        assert(0 <= l && l <= r && r < _n);

        const TW A = TW(a);
        const TW B = TW(b) - TW(2) * TW(a) * TW(l);
        const TW C = TW(a) * TW(l) * TW(l) - TW(b) * TW(l) + TW(c);

        const int32_t lb = l / block_size;
        const int32_t rb = r / block_size;

        if (lb == rb) {
            apply_part_block(lb, l, r + 1, A, B, C);
            return;
        }

        apply_part_block(lb, l, br[lb], A, B, C);
        apply_part_block(rb, bl[rb], r + 1, A, B, C);
        for (int32_t block = lb + 1; block < rb; ++block) {
            apply_whole_block(block, A, B, C);
        }
    }

    //O(sqrt(n)) plus O(block_size) per dirty block, O(n) worst case.
    T seg_min(int32_t l, int32_t r) {
        assert(0 <= l && l <= r && r < _n);

        const int32_t lb = l / block_size;
        const int32_t rb = r / block_size;
        T res = INF;

        if (lb == rb) {
            for (int32_t i = l; i <= r; ++i) res = min(res, eval(lb, i));
            return res;
        }

        for (int32_t i = l; i < br[lb]; ++i) res = min(res, eval(lb, i));
        for (int32_t i = bl[rb]; i <= r; ++i) res = min(res, eval(rb, i));
        for (int32_t block = lb + 1; block < rb; ++block) {
            ensure_min(block);
            res = min(res, mn[block]);
        }

        return res;
    }
};
