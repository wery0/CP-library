#include <bits/stdc++.h>
using namespace std;
class MO_on_tree_weighted {
    struct query {
        int u, v, id;
    };
    struct ordered_query {
        query q;
        int64_t block, right;
    };
    vector<vector<int>> adj;
    vector<int64_t> event_cost;
    vector<query> qarr;
public:
    MO_on_tree_weighted() = default;
    MO_on_tree_weighted(const vector<pair<int, int>>& edges, const vector<int>& toggle_cost): adj(edges.size() + 1), event_cost(adj.size()) {
        assert(toggle_cost.size() == adj.size());
        for (size_t v = 0; v < adj.size(); ++v) {
            assert(toggle_cost[v] >= 0);
            event_cost[v] = 1 + int64_t(toggle_cost[v]);
        }
        for (auto [u, v] : edges) {
            assert(u >= 0 && v >= 0 && size_t(u) < adj.size() && size_t(v) < adj.size());
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }
    void clear() {qarr.clear();}
    void reserve(size_t Q) {qarr.reserve(Q);}
    void add_query(size_t u, size_t v) {
        assert(u < adj.size() && v < adj.size());
        qarr.push_back({int(u), int(v), int(qarr.size())});
    }
    template<typename T, typename Add, typename Remove, typename Answer>
    vector<T> process_queries(Add&& add, Remove&& rem, Answer&& get_answer, bool reuse_answers = false) const {
        vector<T> ans(qarr.size());
        if (qarr.empty()) return ans;
        const size_t n = adj.size();
        vector<int> pr(n), dep(n), branch(n), mass(n), order, stack;
        vector<int64_t> cut(n);
        vector<char> removed(n), active(n);
        order.reserve(n);
        stack.reserve(n);
        auto flip = [&](int v) {
            if (active[v] ^= 1) add(v);
            else rem(v);
        };
        auto move_endpoint = [&](int& from, int to) {
            int x = from, y = to;
            if (x == y) return;
            if (dep[x] < dep[y]) swap(x, y);
            for (int d = dep[x] - dep[y]; d > 0; --d) {
                flip(x);
                x = pr[x];
            }
            while (x != y) {
                flip(x);
                flip(y);
                x = pr[x];
                y = pr[y];
            }
            from = to;
        };
        auto solve = [&](auto&& self, int start, const vector<query>& pending) -> void {
            order.clear();
            order.push_back(start);
            pr[start] = -1;
            mass[start] = 0;
            for (size_t i = 0; i < order.size(); ++i) {
                int v = order[i];
                for (int h : adj[v]) {
                    if (removed[h] || h == pr[v]) continue;
                    pr[h] = v;
                    mass[h] = 0;
                    order.push_back(h);
                }
            }
            for (const auto& [u, v, id] : pending) {
                ++mass[u];
                ++mass[v];
            }
            int c = start;
            for (auto it = order.rbegin(); it != order.rend(); ++it) {
                int v = *it;
                if (mass[v] > int(pending.size())) {
                    c = v;
                    break;
                }
                mass[pr[v]] += mass[v];
            }
            vector<int> roots;
            branch[c] = -1;
            dep[c] = 0;
            cut[c] = 0;
            int64_t prefix = 0;
            for (int h : adj[c]) {
                if (removed[h]) continue;
                int b = int(roots.size());
                roots.push_back(h);
                pr[h] = c;
                dep[h] = 1;
                stack.push_back(h);
                while (!stack.empty()) {
                    int v = stack.back();
                    stack.pop_back();
                    if (v < 0) {
                        prefix += event_cost[~v];
                        continue;
                    }
                    cut[v] = prefix += event_cost[v];
                    branch[v] = b;
                    stack.push_back(~v);
                    for (int x : adj[v]) {
                        if (removed[x] || x == pr[v]) continue;
                        pr[x] = v;
                        dep[x] = dep[v] + 1;
                        stack.push_back(x);
                    }
                }
            }
            vector<vector<query>> children(roots.size());
            {
                vector<ordered_query> batch;
                for (auto q : pending) {
                    int b = branch[q.u];
                    if (b >= 0 && b == branch[q.v]) {
                        children[b].push_back(q);
                    } else {
                        if (cut[q.u] > cut[q.v]) swap(q.u, q.v);
                        batch.push_back({q, 0, cut[q.v]});
                    }
                }
                if (!batch.empty()) {
                    auto left_min = cut[batch.front().q.u], left_max = left_min;
                    auto right_min = batch.front().right, right_max = right_min;
                    for (const auto& item : batch) {
                        auto left = cut[item.q.u];
                        left_min = min(left_min, left);
                        left_max = max(left_max, left);
                        right_min = min(right_min, item.right);
                        right_max = max(right_max, item.right);
                    }
                    const int64_t width = max<int64_t>(1, sqrt(3.0L * (left_max - left_min) * (right_max - right_min) / batch.size()));
                    for (auto& item : batch) {
                        item.block = (cut[item.q.u] - left_min) / width;
                        if (item.block & 1) item.right = -item.right;
                    }
                    sort(batch.begin(), batch.end(), [](const ordered_query& a, const ordered_query& b) {
                        if (a.block != b.block) return a.block < b.block;
                        return a.right != b.right ? a.right < b.right : a.q.u < b.q.u;
                    });
                    int u = c, v = c;
                    add(c);
                    const query* last = nullptr;
                    for (const auto& item : batch) {
                        if constexpr (is_copy_assignable_v<T>) {
                            if (reuse_answers && last && item.q.u == last->u && item.q.v == last->v) {
                                ans[item.q.id] = ans[last->id];
                                continue;
                            }
                            last = &item.q;
                        }
                        if ((branch[u] >= 0 && branch[u] == branch[item.q.v]) || (branch[v] >= 0 && branch[v] == branch[item.q.u])) swap(u, v);
                        move_endpoint(u, item.q.u);
                        move_endpoint(v, item.q.v);
                        ans[item.q.id] = get_answer();
                    }
                    move_endpoint(u, c);
                    move_endpoint(v, c);
                    rem(c);
                }
            }
            removed[c] = 1;
            for (size_t b = 0; b < roots.size(); ++b) {
                if (!children[b].empty()) self(self, roots[b], children[b]);
            }
        };
        solve(solve, 0, qarr);
        return ans;
    }
};
