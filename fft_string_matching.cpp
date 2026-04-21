/**
 * Fast Fourier Transform (FFT) for string matching with multiple characters (A, C, G, T).
 * Uses convolution to count matches for each shift.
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

vector<ll> st2(65);

struct cmpl {
    long double q;
    long double mnim;

    cmpl operator+(cmpl e) const {
        return {q + e.q, mnim + e.mnim};
    }

    cmpl operator-(cmpl e) const {
        return {q - e.q, mnim - e.mnim};
    }

    cmpl operator*(cmpl e) const {
        return {q * e.q - mnim * e.mnim, mnim * e.q + q * e.mnim};
    }
};

ll n, k;
vector<cmpl> w;
vector<ll> rev;   // исправлено: размер будет задан позже

vector<cmpl> fft(vector<cmpl> a, ll n, ll k) {
    for (int i = 0; i < n; ++i) {
        if (i < rev[i]) {
            swap(a[i], a[rev[i]]);
        }
    }
    for (int lvl = 0; lvl < k; ++lvl) {
        for (int st = 0; st < n; st += st2[lvl + 1]) {
            for (int i = st; i < st + st2[lvl]; ++i) {
                cmpl x = a[i], y = a[i + st2[lvl]] * w[((n / st2[lvl + 1]) * i) % n];
                a[i] = x + y;
                a[i + st2[lvl]] = x - y;
            }
        }
    }
    return a;
}

vector<cmpl> ans(vector<cmpl> a, vector<cmpl> b, ll n, ll k) {
    vector<cmpl> a1 = fft(a, n, k), b1 = fft(b, n, k);
    vector<cmpl> c(n);
    for (int i = 0; i < n; ++i) {
        c[i] = a1[i] * b1[i];
    }
    c = fft(c, n, k);
    for (int i = 0; i < n; ++i) {
        c[i].q /= n;
        c[i].mnim /= n;
    }
    reverse(c.begin() + 1, c.end());   // исправлено: безопасный вариант
    return c;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    st2[0] = 1;
    for (int i = 1; i < 65; ++i) {
        st2[i] = st2[i - 1] * 2;
    }
    cin >> n;
    n *= 4;
    string s1, s2;
    cin >> s1 >> s2;
    s1 += s1;
    vector<cmpl> a(n), b(n);
    reverse(all(s2));
    for (int i = 0; i < 65; ++i) {
        if (n == st2[i]) {
            k = i;
            break;
        }
    }
    a.resize(n, {0, 0});
    b.resize(n, {0, 0});
    w.resize(n);
    rev.resize(n, 0);
    w[0] = {1, 0};
    w[1] = {cos(2 * PI / n), sin(2 * PI / n)};
    for (int i = 2; i < n; ++i) {
        w[i] = w[i - 1] * w[1];
    }
    for (int i = 0; i < n; ++i) {
        rev[i] = i;
    }
    for (int i = 1; i < n; ++i) {
        rev[i] = (rev[i / 2] / 2) + ((i & 1) << (k - 1));
    }
    ll mx = -inf;
    for (int i = 0; i < n / 2; ++i) {
        if (s1[i] == 'A') {
            a[i] = {1, 0};
        } else {
            a[i] = {0, 0};
        }
    }
    for (int i = 0; i < n / 4; ++i) {
        if (s2[i] == 'A') {
            b[i] = {1, 0};
        } else {
            b[i] = {0, 0};
        }
    }
    vector<cmpl> cop = ans(a, b, n, k);
    vector<int> ansind(n / 4, 0);
    for (int i = 1; i <= n / 4; ++i) {
        ansind[i - 1] += round(cop[i].q);
    }
    a.assign(n, {0, 0});
    b.assign(n, {0, 0});
    rev.assign(n, 0);
    w[0] = {1, 0};
    w[1] = {cos(2 * PI / n), sin(2 * PI / n)};
    for (int i = 2; i < n; ++i) {
        w[i] = w[i - 1] * w[1];
    }
    for (int i = 0; i < n; ++i) {
        rev[i] = i;
    }
    for (int i = 1; i < n; ++i) {
        rev[i] = (rev[i / 2] / 2) + ((i & 1) << (k - 1));
    }
    for (int i = 0; i < n / 2; ++i) {
        if (s1[i] == 'C') {
            a[i] = {1, 0};
        } else {
            a[i] = {0, 0};
        }
    }
    for (int i = 0; i < n / 4; ++i) {
        if (s2[i] == 'C') {
            b[i] = {1, 0};
        } else {
            b[i] = {0, 0};
        }
    }
    cop = ans(a, b, n, k);
    for (int i = 1; i <= n / 4; ++i) {
        ansind[i - 1] += round(cop[i].q);
    }
    a.assign(n, {0, 0});
    b.assign(n, {0, 0});
    rev.assign(n, 0);
    w[0] = {1, 0};
    w[1] = {cos(2 * PI / n), sin(2 * PI / n)};
    for (int i = 2; i < n; ++i) {
        w[i] = w[i - 1] * w[1];
    }
    for (int i = 0; i < n; ++i) {
        rev[i] = i;
    }
    for (int i = 1; i < n; ++i) {
        rev[i] = (rev[i / 2] / 2) + ((i & 1) << (k - 1));
    }
    for (int i = 0; i < n / 2; ++i) {
        if (s1[i] == 'G') {
            a[i] = {1, 0};
        } else {
            a[i] = {0, 0};
        }
    }
    for (int i = 0; i < n / 4; ++i) {
        if (s2[i] == 'G') {
            b[i] = {1, 0};
        } else {
            b[i] = {0, 0};
        }
    }
    cop = ans(a, b, n, k);
    for (int i = 1; i <= n / 4; ++i) {
        ansind[i - 1] += round(cop[i].q);
    }
    a.assign(n, {0, 0});
    b.assign(n, {0, 0});
    rev.assign(n, 0);
    w[0] = {1, 0};
    w[1] = {cos(2 * PI / n), sin(2 * PI / n)};
    for (int i = 2; i < n; ++i) {
        w[i] = w[i - 1] * w[1];
    }
    for (int i = 0; i < n; ++i) {
        rev[i] = i;
    }
    for (int i = 1; i < n; ++i) {
        rev[i] = (rev[i / 2] / 2) + ((i & 1) << (k - 1));
    }
    for (int i = 0; i < n / 2; ++i) {
        if (s1[i] == 'T') {
            a[i] = {1, 0};
        } else {
            a[i] = {0, 0};
        }
    }
    for (int i = 0; i < n / 4; ++i) {
        if (s2[i] == 'T') {
            b[i] = {1, 0};
        } else {
            b[i] = {0, 0};
        }
    }
    cop = ans(a, b, n, k);
    for (int i = 1; i <= n / 4; ++i) {
        ansind[i - 1] += round(cop[i].q);
    }
    int ansi = -1;
    for (int i = 0; i < n / 4; ++i) {
        if (mx < 1ll * ansind[i]) {
            mx = 1ll * ansind[i];
            ansi = i;
        }
        cout << ansind[i] << " ";
    }
    // cout << mx << " " << ansi + n;
    return 0;
}