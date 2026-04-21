/**
 * Centroid decomposition with FFT to count pairs at each distance.
 */

#include <algorithm>
#include <bitset>
#include <cmath>
#include <complex>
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
#define int long long
const int inf = 1e9 + 7;
using cd = complex<double>;
const long double PI = acos(-1);

vector<cd> fft(vector<cd> poly, bool rev) {
    int sz = poly.size(), logn = log2(sz);
    for (int i = 0; i < sz; ++i) {
        int k = 0;
        for (int l = 0; l < logn; ++l)
            k |= ((i >> l & 1) << (logn - l - 1));
        if (i < k)
            swap(poly[i], poly[k]);
    }
    cd w1 = (cd) polar((long double) 1.0, (rev ? -2 : 2) * PI / sz);
    vector<cd> rt(logn, w1);
    for (int i = 1; i < logn; ++i)
        rt[i] = rt[i - 1] * rt[i - 1];
    for (int len = 2, j = logn - 1; len <= sz; len <<= 1, --j) {
        cd w = rt[j];
        for (int l = 0; l < sz; l += len) {
            cd pw = 1;
            int r = l + len - 1, m = (l + r) / 2;
            for (int i = l; i <= m; ++i) {
                cd t = poly[r - m + i] * pw;
                poly[r - m + i] = poly[i] - t;
                poly[i] += t;
                pw *= w;
            }
        }
    }
    return poly;
}

vector<cd> evaluate(const vector<ll> &a, int sz) {
    vector<cd> poly(sz);
    for (int i = 0; i < sz; ++i)
        poly[i] = (i < (int)a.size() ? a[i] : 0);
    return fft(poly, false);
}

vector<ll> mul(const vector<ll> &a, const vector<ll> &b) {
    int sz = 1;
    while (sz < max(a.size(), b.size()))
        sz <<= 1;
    sz <<= 1;
    auto va = evaluate(a, sz), vb = evaluate(b, sz);
    vector<cd> v(sz);
    for (int i = 0; i < sz; ++i)
        v[i] = va[i] * vb[i];
    auto inv = fft(v, true);
    vector<ll> res(sz);
    for (int i = 0; i < sz; ++i)
        res[i] = round(real(inv[i]) / sz);
    return res;
}

vector<ll> sqr(vector<ll> &a) {
    return mul(a, a);
}

int size(int v, vector<vector<int>> &gr, vector<int> &sz, vector<bool> &is_cent, int p = -1) {
    sz[v] = 1;
    for (int u: gr[v])
        if (u != p && !is_cent[u])
            sz[v] += size(u, gr, sz, is_cent, v);
    return sz[v];
}

int centroid(int v, vector<vector<int>> &gr, vector<int> &sz, vector<bool> &is_cent, int sz_root, int p = -1) {
    for (int u: gr[v])
        if (!is_cent[u] && u != p && sz[u] * 2 >= sz_root)
            return centroid(u, gr, sz, is_cent, sz_root, v);
    return v;
}

void dfs(int v, int d, vector<vector<int>> &gr, vector<bool> &is_cent, vector<ll> &dist, int p = -1) {
    while ((int)dist.size() <= d)
        dist.push_back(0);
    ++dist[d];
    for (int u: gr[v])
        if (u != p && !is_cent[u])
            dfs(u, d + 1, gr, is_cent, dist, v);
}

void solve(int v, vector<vector<int>> &gr, vector<int> &sz, vector<bool> &is_cent, vector<ll> &ans) {
    int c = centroid(v, gr, sz, is_cent, size(v, gr, sz, is_cent));
    is_cent[c] = true;
    vector<ll> dist;
    dfs(c, 0, gr, is_cent, dist);
    dist = sqr(dist);
    for (int i = 0; i < min((int)dist.size(), (int)ans.size()); ++i)
        ans[i] += dist[i];
    for (int u: gr[c])
        if (!is_cent[u]) {
            dist.clear();
            dfs(u, 1, gr, is_cent, dist);
            dist = sqr(dist);
            for (int i = 0; i < min((int)dist.size(), (int)ans.size()); ++i)
                ans[i] -= dist[i];
            solve(u, gr, sz, is_cent, ans);
        }
}

vector<ll> ans(vector<vector<int>> &gr) {
    int n = gr.size();
    vector<int> sz(n);
    vector<bool> is_cent(n);
    vector<ll> ans(n);
    solve(0, gr, sz, is_cent, ans);
    return ans;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    vector<vector<int>> gr(n);
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        --u, --v;
        gr[u].push_back(v);
        gr[v].push_back(u);
    }
    auto res = ans(gr);
    for (int i = 1; i < n; ++i)
        cout << res[i] / 2 << '\n';
}