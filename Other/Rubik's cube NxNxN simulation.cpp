struct rotation {
    char s, t; int k; char d;

    void read() {
        cin >> s >> t >> k >> d; --k;
    }

    void self_inv() {
        d = d == 'L' ? 'R' : d == 'R' ? 'L' : d == 'U' ? 'D' : 'U';
    }

    void print() {
        cout << s << ' ' << t << ' ' << k + 1 << ' ' << d << '\n';
    }
};

struct side {
    int n;
    vector<vector<char>> m;
    int cw = 0;

    side() = default;
    side(int n): n(n), m(n, vector<char>(n)) {
        read();
    }

    void read() {
        for (int i = 0; i < n; ++i) {
            string s; cin >> s;
            for (int j = 0; j < n; ++j) {
                m[i][j] = s[j];
            }
        }
    }

    char& operator()(int i, int j) {
        return cw == 0 ? m[i][j] : cw == 1 ? m[n - 1 - j][i] : cw == 2 ? m[n - 1 - i][n - 1 - j] : m[j][n - 1 - i];
    }

    void print() {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cout << (*this)(i, j);
            }
            cout << '\n';
        }
    }
};

struct cube {
    int n;
    side f, b, l, r, u, d;

    void cyc(char& n, char& b, char& c, char& d, char dir) {
        if (dir == 'L' || dir == 'D') {
            char st = n;
            n = b;
            b = c;
            c = d;
            d = st;
        } else {
            char st = n;
            n = d;
            d = c;
            c = b;
            b = st;
        }
    }

    void move_rows(side& n, side& b, side& c, side& d, int i, char dir) {
        for (int j = 0; j < n.n; ++j) {
            cyc(n(i, j), b(i, j), c(i, j), d(i, j), dir);
        }
    }

    void move_cols(side& n, side& b, side& c, side& d, int j, char dir) {
        for (int i = 0; i < n.n; ++i) {
            cyc(n(i, j), b(i, j), c(n.n - 1 - i, n.n - 1 - j), d(i, j), dir);
        }
    }

    void rotate_outer(side& first, side& last, int k, char dir) {
        int step = (dir == 'R' || dir == 'U') ? 1 : 3;
        if (k == 0) first.cw = (first.cw + 4 - step) % 4;
        if (k == first.n - 1) last.cw = (last.cw + step) % 4;
    }

    cube() = default;
    cube(int n): n(n) {
        f = side(n);
        b = side(n);
        l = side(n);
        r = side(n);
        u = side(n);
        d = side(n);
    }

    void apply_rot(rotation rot) {
        auto& [s, t, k, dd] = rot;
        if (t == 'H' ? s == 'U' : (s == 'B' || s == 'L')) {
            k = n - 1 - k;
            rot.self_inv();
        }
        if (t == 'H' && s != 'U' && s != 'D') {
            move_rows(f, r, b, l, k, dd);
            rotate_outer(u, d, k, dd);
        } else if (t == 'V' && s != 'R' && s != 'L') {
            move_cols(f, u, b, d, k, dd);
            rotate_outer(l, r, k, dd);
        } else {
            for (int i = 0; i < n; ++i) cyc(r(i, k), u(n - 1 - k, i), l(n - 1 - i, n - 1 - k), d(k, n - 1 - i), dd);
            rotate_outer(f, b, k, dd);
        }
    }

    void print() {
        vector o(n * 3, vector<char>(n * 4, ' '));
        auto write = [&](side& s, int x, int y) {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    o[x + i][y + j] = s(i, j);
                }
            }
        };
        write(u, 0, n);
        write(l, n, 0);
        write(f, n, n);
        write(r, n, n * 2);
        write(b, n, n * 3);
        write(d, n * 2, n);
        for (int i = 0; i < o.size(); ++i) {
            for (int j = 0; j < o[i].size(); ++j) {
                cout << o[i][j];
            }
            cout << '\n';
        }
        cout << '\n';
    }
};
