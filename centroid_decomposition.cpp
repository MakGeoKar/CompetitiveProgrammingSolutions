/**
 * Centroid decomposition of a tree for distance queries.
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
typedef long long ll;
const ll inf = 1e9 + 7;
const ll C = 26;
const int MAXN = 105;
#define all(x) (x).begin(), (x).end()

struct centroid_decomposition {
    vector<bool> is_centroid;
    vector<vector<int>> gr;
    vector<vector<pair<int, int>>> parent;
    vector<int> sz, color;
    vector<unordered_map<int, int>> ans;
    int n;

    int size(int v, int p) {
        sz[v] = 1;
        for (int u: gr[v])
            if (u != p && !is_centroid[u])
                sz[v] += size(u, v);
        return sz[v];
    }

    int centroid(int v, int p, int sz_root) {
        for (int u: gr[v])
            if (u != p && !is_centroid[u] && sz[u] * 2 > sz_root)
                return centroid(u, v, sz_root);
        return v;
    }

    void dfs(int v, int p, int d, int now_centroid, unordered_map<int, int> &now) {
        parent[v].push_back({now_centroid, d});
        if (now.count(color[v]))
            now[color[v]] = min(now[color[v]], d);
        else
            now[color[v]] = d;
        for (int u: gr[v])
            if (u != p && !is_centroid[u])
                dfs(u, v, d + 1, now_centroid, now);
    }

    void build(int v) {
        size(v, v);
        int c = centroid(v, v, sz[v]);
        is_centroid[c] = true;
        unordered_map<int, int> now = {{color[c], 0}};
        parent[c].push_back({c, 0});
        for (int u: gr[c])
            if (!is_centroid[u])
                dfs(u, c, 1, c, now), build(u);
        ans[c] = now;
    }

    centroid_decomposition(vector<vector<int>> &g, vector<int> &c) {
        n = g.size();
        color = c;
        sz.assign(n, 0);
        ans.resize(n);
        parent.assign(n, {});
        is_centroid.assign(n, false);
        gr = g;
        build(0);
    }

    int get(int v, int c) {
        int res = 1e9;
        for (auto u: parent[v])
            if (ans[u.first].count(c))
                res = min(res, ans[u.first][c] + u.second);
        return res == 1e9 ? -1 : res;
    }
};

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> gr(n);
    for (int i = 1; i < n; ++i) {
        int p;
        cin >> p;
        gr[i].push_back(p);
        gr[p].push_back(i);
    }
    vector<int> color(n);
    for (int &i: color)
        cin >> i;
    centroid_decomposition tr(gr, color);
    int q;
    cin >> q;
    while (q--) {
        int v, c;
        cin >> v >> c;
        cout << tr.get(v, c) << ' ';
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}