/**
 * Aho-Corasick automaton for multiple pattern matching.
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
const ll inf = 1e18 + 7;
const ll C = 26;
const double PI = acos(-1);
#define all(x) (x).begin(), (x).end()

const int K = 26;

struct node {
    int link, p, last, term, to[K], go[K];

    node(int par, int ch) {
        link = -1, term = 0;
        p = par, last = ch;
        fill(to, to + K, -1);
        fill(go, go + K, -1);
    }
};

vector<node> tree;

int create(int par, int ch) {
    tree.push_back(node(par, ch));
    return tree.size() - 1;
}

void init() {
    create(-1, -1);
}

vector<int> res;

void add(vector<int> &s) {
    int v = 0;
    for (int i: s) {
        if (tree[v].to[i] == -1)
            tree[v].to[i] = create(v, i);
        v = tree[v].to[i];
    }
    res.push_back(v);
}

int go(int v, int ch);

int link(int v) {
    if (tree[v].link == -1) {
        if (v == 0 || tree[v].p == 0)
            tree[v].link = 0;
        else
            tree[v].link = go(link(tree[v].p), tree[v].last);
    }
    return tree[v].link;
}

int go(int v, int ch) {
    if (tree[v].go[ch] == -1) {
        if (tree[v].to[ch] != -1)
            tree[v].go[ch] = tree[v].to[ch];
        else if (v == 0)
            tree[v].go[ch] = 0;
        else
            tree[v].go[ch] = go(link(v), ch);
    }
    return tree[v].go[ch];
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    tree.resize(n, node(-1, -1));
    for (int i = 0; i < n; ++i) {
        tree[i].term = 1;
        int k;
        cin >> k;
        while (k--) {
            int j;
            cin >> j;
            --j;
            char ch;
            cin >> ch;
            tree[j] = node(i, ch - 'a');
            tree[i].to[ch - 'a'] = j;
        }
    }
    int m;
    cin >> m;
    while (m--) {
        string s;
        cin >> s;
        vector<int> ss;
        for (int i = 0; i < (int)s.size(); ++i)
            ss.push_back(s[i] - 'a');
        add(ss);
    }
    vector<vector<int>> gr(tree.size());
    for (int i = 0; i < (int)tree.size(); ++i)
        gr[link(i)].push_back(i);
    vector<int> sz(tree.size());
    auto dfs = [&](auto self, int v) -> int {
        sz[v] = tree[v].term;
        for (int u: gr[v])
            if (u != v)
                sz[v] += self(self, u);
        return sz[v];
    };
    dfs(dfs, 0);
    int ans = 0;
    for (int i: res)
        ans += sz[i];
    cout << ans;
    return 0;
}