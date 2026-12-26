//Solves equation x ^ k = a (mod p), p is prime
template<typename T>
T kth_root_mod(T k, T a, T p) {
    auto binpow = [&](T x, T k) {
        T o = 1;
        for (; k; k >>= 1) {
            if (k & 1) o = o * x % p;
            x = x * x % p;
        }
        return o;
    };
    if (a == 0) return 0;
    if (k == 0) return a == 1 ? 0 : -1;
    const T inv_a = binpow(a, p - 2);
    T g = primitive_root(p, false);
    auto sols = discrete_log(g, binpow(inv_a, k), p, false);
    if (sols.empty()) return -1;
    T x = binpow(binpow(g, sols[0]), k);
    return binpow(x, k) == a ? x : -1;
}
