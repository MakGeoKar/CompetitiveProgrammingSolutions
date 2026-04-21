/**
 * Persistent segment tree (主席树) for k-th order statistic queries.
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

#define trace(x) cerr << #x << ": " << (x) << endl
// #define int int_fast64_t
#define all(a) a.begin(), a.end()
#define rall(a) a.rbegin(), a.rend()

struct persistent_segment_tree {
    struct node {
        int l = -1, r = -1;
        int val;

        node(int v) {
            val = v;
        }

        node(int v, int tl, int tr) {
            val = v, l = tl, r = tr;
        }
    };

    vector<node> tree;
    vector<int> roots;
    int n, _ = 0;

    persistent_segment_tree(int l, int def = 0) {
        build(vector<int>(l, def));
    }

    persistent_segment_tree(vector<int> st) {
        build(st);
    }

    int create(node a) {
        tree.push_back(a);
        return tree.size() - 1;
    }

    int build(int l, int r, const vector<int>& st) {
        if (l == r)
            return create({ st[l] });
        int m = (l + r) / 2;
        int il = build(l, m, st), ir = build(m + 1, r, st);
        return create({ tree[il].val + tree[ir].val, il, ir });
    }

    int upd(int v, int pos, int tl, int tr, int val) {
        if (tl == pos && tr == pos) {
            return create({ val });
        }
        int tm = (tl + tr) / 2;
        if (pos <= tm) {
            int i = upd(tree[v].l, pos, tl, tm, val);
            return create({ tree[i].val + tree[tree[v].r].val, i, tree[v].r });
        } else {
            int i = upd(tree[v].r, pos, tm + 1, tr, val);
            return create({ tree[tree[v].l].val + tree[i].val, tree[v].l, i });
        }
    }

    int get_rec(int left_root, int right_root, int k, int tl, int tr) {
        if (tl == tr)
            return tl;
        int now = (tree[tree[right_root].l].val - tree[tree[left_root].l].val), tm = (tl + tr) / 2;
        if (now >= k)
            return get_rec(tree[left_root].l, tree[right_root].l, k, tl, tm);
        else
            return get_rec(tree[left_root].r, tree[right_root].r, k - now, tm + 1, tr);
    }

    void upd(int root, int pos, int val) {
        roots.push_back(upd(roots[root], pos, 0, n - 1, val));
    }

    int get(int l, int r, int k) {
        return get_rec(roots[l], roots[r], k, 0, n - 1);
    }

    void build(const vector<int>& st) {
        n = st.size();
        tree.reserve(13200000);
        roots.push_back(build(0, n - 1, st));
    }
};

template<class T>
inline T mod(T a, T MOD = (T)(1e9 + 7)) {
    return (a % MOD + MOD) % MOD;
}

void solve() {
    int n, l, m;
    cin >> n;
    vector<int> v(n);
    cin >> v[0] >> l >> m;
    for (int i = 1; i < n; ++i)
        v[i] = mod((1ll * v[i - 1] * l + m), (long long)(1e9));
    unordered_map<int, int> convert;
    vector<int> rev;
    vector<int> a = v;
    sort(all(v));
    for (int i : v)
        if (!convert.count(i))
            convert[i] = convert.size(), rev.push_back(i);
    for (int i = 0; i < n; ++i)
        v[i] = convert[a[i]];
    persistent_segment_tree tree(n, 0);
    vector<int> now(n, 0);
    for (int i = 0; i < n; ++i)
        tree.upd(i, v[i], ++now[v[i]]);
    int b;
    cin >> b;
    long long ans = 0;
    for (int i = 0; i < b; ++i) {
        long long g, x, lx, mx, y, ly, my, k, lk, mk;
        cin >> g >> x >> lx >> mx >> y >> ly >> my >> k >> lk >> mk;
        long long lasti = min(x, y), lastj = max(x, y);
        for (int j = 0; j < g; ++j) {
            ans += rev[tree.get(lasti - 1, lastj, k)];
            long long nowx = mod((lasti - 1) * lx + mx, n * 1ll) + 1, nowy = mod((lastj - 1) * ly + my, n * 1ll) + 1;
            lasti = min(nowx, nowy), lastj = max(nowx, nowy);
            k = mod((k - 1) * lk + mk, lastj - lasti + 1) + 1;
        }
    }
    cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}