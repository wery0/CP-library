bool check(int n, int m, int x1, int y1, int x2, int y2) {
    if (min(x1, x2) < 0 || max(x1, x2) >= n || min(y1, y2) < 0 || max(y1, y2) >= m) return false;
    if (x1 == x2 && y1 == y2) return n == 1 && m == 1;
    if (n > m) {
        swap(n, m), swap(x1, y1), swap(x2, y2);
    }
    if (y1 > y2 || (y1 == y2 && x1 > x2)) {
        swap(x1, x2), swap(y1, y2);
    }
    int c1 = (x1 ^ y1) & 1, c2 = (x2 ^ y2) & 1;
    if (n % 2 == 1 && m % 2 == 1) {
        if (c1 != 0 || c2 != 0) {
            return false;
        }
    } else if (c1 == c2) {
        return false;
    }
    if (n == 1) {
        return y1 == 0 && y2 == m - 1;
    } else if (n == 2) {
        return !(y1 == y2 && y1 != 0 && y1 != m - 1);
    } else if (n == 3) {
        return !(m % 2 == 0 && c1 == 1 && (y1 < y2 - 1 || (x1 == 1 && y1 < y2)));
    }
    return true;
}

bool vis[5][5];
int dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
string op = "LRUD";
bool brute(int n, int m, int x1, int y1, int x2, int y2, int x, int y, string &cur) {
    if (x == x2 && y == y2) {
        return cur.size() == n * m - 1;
    }
    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], ny = y + dy[i];
        if (0 <= nx && nx < n && 0 <= ny && ny < m && !vis[nx][ny]) {
            cur.push_back(op[i]), vis[nx][ny] = true;
            if (brute(n, m, x1, y1, x2, y2, nx, ny, cur)) {
                return true;
            }
            cur.pop_back(), vis[nx][ny] = false;
        }
    }
    return false;
}

//Constructs hamiltonian path that starts in (x1, y1) and ends in (x2, y2) on n*m grid if it exists
string solve(int n, int m, int x1, int y1, int x2, int y2) {
    if (!check(n, m, x1, y1, x2, y2)) return {};
    bool flip = false, rev = false;
    if (n > m) {
        swap(n, m), swap(x1, y1), swap(x2, y2), flip = true;
    }
    if (y1 > y2 || (y1 == y2 && x1 > x2)) {
        swap(x1, x2), swap(y1, y2), rev = true;
    }
    string ans;
    if (n == 1) {
        ans.assign(m - 1, 'R');
    } else if (m <= 5) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                vis[i][j] = false;
            }
        }
        vis[x1][y1] = true;
        brute(n, m, x1, y1, x2, y2, x1, y1, ans);
    } else {
        int w = m / 4 * 2; // An even strip keeps parity and balances recursion.
        if (y1 >= w || y2 < m - w) {
            bool mirror = false;
            if (y2 < m - w) {
                mirror = true;
                y1 = m - 1 - y1, y2 = m - 1 - y2;
                swap(x1, x2), swap(y1, y2);
            }
            string ansr = solve(n, m - w, x1, y1 - w, x2, y2 - w);
            int cx = x1, cy = y1 - w, nx, ny;
            size_t i = 0;
            for (char c : ansr) {
                int j = find(op.begin(), op.end(), c) - op.begin();
                nx = cx + dx[j], ny = cy + dy[j];
                if (cy == 0 && ny == 0) {
                    break;
                }
                i++;
                cx = nx, cy = ny;
            }
            if (i == ansr.size()) return {};
            string ansl = solve(n, w, cx, w - 1, nx, w - 1);
            ans = ansr.substr(0, i) + "L" + ansl + "R" + ansr.substr(i + 1);
            if (mirror) {
                reverse(ans.begin(), ans.end());
                for (char &c : ans) {
                    if (c == 'U' || c == 'D') {
                        c ^= 'U' ^ 'D';
                    }
                }
            }
        } else {
            for (int i = 0; i < n; ++i) {
                if (check(n, w, x1, y1, i, w - 1) && check(n, m - w, i, 0, x2, y2 - w)) {
                    string ansl = solve(n, w, x1, y1, i, w - 1);
                    string ansr = solve(n, m - w, i, 0, x2, y2 - w);
                    ans = ansl + "R" + ansr;
                    break;
                }
            }
        }
    }
    if (rev) {
        reverse(ans.begin(), ans.end());
        for (char &c : ans) {
            if (c == 'L' || c == 'R') {
                c ^= 'L' ^ 'R';
            } else {
                c ^= 'U' ^ 'D';
            }
        }
    }
    if (flip) {
        for (char &c : ans) {
            if (c == 'R' || c == 'D') {
                c ^= 'R' ^ 'D';
            } else {
                c ^= 'L' ^ 'U';
            }
        }
    }
    return ans;
}
