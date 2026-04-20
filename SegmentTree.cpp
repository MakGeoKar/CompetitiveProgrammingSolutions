/**
 * Segment Tree with lazy propagation for range updates and range maximum queries.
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

#define int long long

#define all(a) (a).begin(), (a).end()

const int k = 10, mod = 1e9 + 7;
int n;
vector <int> a;
struct Node{
    int val;
    int mod;
};
vector <Node> tree;
void build(int v, int l, int r){
    if(l + 1 == r){
        tree[v] = {a[l], 0};
        return;
    }
    int m = (r + l) / 2;
    build(2 * v + 1, l, m);
    build(2 * v + 2, m, r);
    tree[v] = {max(tree[2 * v + 1].val, tree[2 * v + 2].val), 0};
}

void push(int v, int l, int r){
    if(l + 1 == r || tree[v].mod == 0){
        return;
    }
    tree[2 * v + 1].mod += tree[v].mod;
    tree[2 * v + 2].mod += tree[v].mod;
    tree[2 * v + 1].val += tree[v].mod;
    tree[2 * v + 2].val += tree[v].mod;
    tree[v].mod = 0;
}

void change(int v, int l, int r, int ql, int qr, int x){
    if(l >= qr || ql >= r){
        return;
    }
    if(ql <= l && r <= qr){
        tree[v].mod += x;
        tree[v].val += x;
        return;
    }
    push(v, l, r);
    int m = (r + l) / 2;
    change(2 * v + 1, l, m, ql, qr, x);
    change(2 * v + 2, m, r, ql, qr, x);
    tree[v].val = max(tree[2 * v + 1].val, tree[2 * v + 2].val);
}

int get(int v, int l, int r, int ql, int qr){
    if(l >= qr || ql >= r){
        return -1e18;
    }
    if(ql <= l && r <= qr){
        return tree[v].val;
    }
    push(v, l, r);
    int m = (r + l) / 2;
    return max(get(2 * v + 1, l, m, ql, qr), get(2 * v + 2, m, r, ql, qr));
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> n;
    a.resize(n);
    tree.resize(4 * n);
    for(int i = 0; i < n; ++i){
        cin >> a[i];
    }
    build(0, 0, n);
    ll p;
    cin >> p;
    char s;
    build(0, 0, n);
    for(ll i = 0; i < p; i++){
        cin >> s;
        ll x, y;
        cin >> x >> y;
        x--;
        if(s == 'a'){
            ll t;
            cin >> t;
            change(0, 0, n, x, y, t);
        } else{
            cout << get(0, 0, n, x, y) << '\n';
        }
    }
    return 0;
}
