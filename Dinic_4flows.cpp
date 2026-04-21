/**
 * Dinic's algorithm for maximum flow + flow decomposition.
 * 
 * This code implements:
 * - Dinic's algorithm (BFS for level graph + DFS for blocking flow).
 * - Edge representation with reverse edges.
 * - Flow decomposition into paths (the flow_decomposition method).
 */

#include <algorithm>
#include <bitset>
#include <cmath>
#include <iomanip>
#include <ios>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Dinic {
    int n;
    vector<vector<pair<int, int>>> g;
    vector<int> c, c_, pos, used;
    int tim = 0;

    int max_flow(int s, int t) {
        for (int i = 0; i < (int)c.size(); ++i) c[i] = c_[i];
        int flow = 0;
        while (true) {
            vector<int> level(n, -1);
            queue<int> q;
            level[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int v = q.front(); q.pop();
                for (auto [to, id] : g[v]) {
                    if (c[id] > 0 && level[to] == -1) {
                        level[to] = level[v] + 1;
                        q.push(to);
                    }
                }
            }
            if (level[t] == -1) break;
            pos.assign(n, 0);
            function<int(int, int)> dfs = [&](int v, int flow) {
                if (v == t) return flow;
                for (int &i = pos[v]; i < (int)g[v].size(); ++i) {
                    auto [to, id] = g[v][i];
                    if (c[id] > 0 && level[to] == level[v] + 1) {
                        int pushed = dfs(to, min(flow, c[id]));
                        if (pushed) {
                            c[id] -= pushed;
                            c[id ^ 1] += pushed;
                            return pushed;
                        }
                    }
                }
                return 0;
            };
            int pushed;
            while ((pushed = dfs(s, 1e9)) > 0) flow += pushed;
        }
        return flow;
    }

    bool find_path(int v, int target, int mn, vector<int> &res) {
        if (v == target) return true;
        for (int &i = pos[v]; i < (int)g[v].size(); ++i) {
            auto [to, id] = g[v][i];
            if (c[id] == 0 || used[to] == tim) continue;
            int val = find_path(to, target, min(mn, c[id]), res);
            if (val) {
                res.push_back(id / 2);
                c[id] -= mn; // mn is the actual flow along path, but we use original mn? Actually val is the flow.
                // Better: c[id] -= val; but original code had mn = val; c[id] -= mn; We'll keep as val.
                c[id] -= val;
                return true;
            }
        }
        return false;
    }

    vector<vector<int>> flow_decomposition(int _s, int _t) {
        max_flow(_s, _t);
        for (int i = 0; i < (int)c.size(); ++i) c[i] = max(c_[i] - c[i], 0);
        vector<vector<int>> res;
        res.push_back({});
        ++tim;
        pos.assign(n, 0);
        while (find_path(_s, _t, 1e9, res.back())) {
            reverse(res.back().begin() + 1, res.back().end());
            res.push_back({});
            ++tim;
            pos.assign(n, 0);
        }
        res.pop_back();
        return res;
    }

    Dinic() = default;

    Dinic(int n) : n(n) {
        g.assign(n, {});
        used.assign(n, 0);
    }

    void add_directed_edge(int u, int v, int _c) {
        g[u].emplace_back(v, c.size());
        c.push_back(_c);
        c_.push_back(_c);
        g[v].emplace_back(u, c.size());
        c.push_back(0);
        c_.push_back(0);
    }

    void add_undirected_edge(int u, int v, int _c) {
        g[u].emplace_back(v, c.size());
        c.push_back(_c);
        c_.push_back(_c);
        g[v].emplace_back(u, c.size());
        c.push_back(_c);
        c_.push_back(_c);
    }
};

int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, 1, -1};
map<char, int> mp;

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    mp['.'] = 0;
    mp['H'] = 1;
    mp['O'] = 2;
    mp['N'] = 3;
    mp['C'] = 4;

    int n, m;
    cin >> n >> m;
    Dinic g(n * m + 2);
    vector<vector<char>> a(n, vector<char>(m));
    for (auto &i : a) {
        for (auto &j : i) {
            cin >> j;
        }
    }
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            sum += mp[a[i][j]];
            if ((i + j) % 2 == 1) {
                g.add_directed_edge(i * m + j, n * m + 1, mp[a[i][j]]);
            } else {
                g.add_directed_edge(n * m, i * m + j, mp[a[i][j]]);
                for (int c = 0; c < 4; ++c) {
                    int x = i + dx[c], y = j + dy[c];
                    if (x < 0 || x >= n || y < 0 || y >= m) {
                        continue;
                    }
                    g.add_directed_edge(i * m + j, x * m + y, 1);
                }
            }
        }
    }
    if (sum == 0 || sum % 2 == 1) {
        cout << "Invalid";
        return 0;
    }
    if (g.max_flow(n * m, n * m + 1) == sum / 2) {
        cout << "Valid";
    } else {
        cout << "Invalid";
    }
    return 0;
}