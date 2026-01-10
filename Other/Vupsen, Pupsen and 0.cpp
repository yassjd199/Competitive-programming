// Author: yassjd199
//https://codeforces.com/contest/1582/problem/D

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef pair<int, int> pii;
typedef pair<long long, long long> pll;
typedef vector<int> vii;
typedef vector<long long> vll;
double eps = std::numeric_limits<double>::epsilon();
#define f first
#define s second
#define pb push_back
#define endl '\n'
#define ll long long int
#define ull unsigned long long int
const int dx[4] = { 0, 0, -1, 1 }, dy[4] = { -1, 1, 0, 0 };
// const int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1}, dy[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
const int N = 1e6 + 1, M = 30, MOD = 1e9 + 7;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
template <typename T>
using Set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <typename K, typename V>
using Map = tree<K, V, less<K>, rb_tree_tag, tree_order_statistics_node_update>;

void dbg_out() { cerr << endl; }
template <typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) {
    cerr << ' ' << H;
    dbg_out(T...);
}
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

// 1 - indexed BIT
// ll fn[N];
// void inc(int x, ll val) { for (;x < N;x += x & (-x)) fn[x] += val; }
// ll query(int x) { ll res = 0ll;for (;x;x -= x & (-x)) res += fn[x];return res; }
// ll query(int l, int r) { return l == 0 ? query(r) : query(r) - query(l - 1); }


// int p[N];
// int r[N];
// int sz;

// int find(int e) { return ((p[e] == e) ? e : p[e] = find(p[e])); }
// bool merg(int a, int b) {
//     a = find(a), b = find(b);
//     if (a == b) return 0;
//     if (r[a] > r[b]) swap(a, b);
//     r[a] += r[b];
//     p[b] = a;
//     sz--;
//     return 1;
// }
// bool sameComp(int a, int b) {
//     return find(a) == find(b);
// }
ll mod_exp(ll b, ll p, ll m = MOD) {
    ll x = 1;
    while (p) {
        if (p & 1)
            x = (x * b) % m;
        b = (b * b) % m;
        p = p >> 1;
    }
    return x;
}

ll gcd(ll a, ll b) {
    return b ? a : gcd(b, a % b);
}

ll lcm(ll a, ll b) {
    return a * (b / gcd(a, b));
}

void testcase() {
    int n; cin >> n;
    vii A(n);
    for (auto& x : A) {
        cin >> x;
    }
    vii B(n, MOD);
    if (n & 1) {
        bool ok = 0;
        for (int k = 0; k < n;k++) {
            for (int i = 0; i < n; i++) {
                if (k == i) continue;
                if (A[i] + A[k]) {
                    for (int j = 0; j < n;j++) {
                        if (j == i || j == k) continue;
                        ll lc = lcm(A[k] + A[i], A[j]);
                        B[j] = -lc / (A[j]);
                        B[k] = B[i] = lc / (A[i] + A[k]);
                        ok = 1;
                        break;
                    }
                }
                if (ok) break;
            }
            if (ok) break;
        }
    }
    for (int i = 0, j = 0; i < n;i++) {
        if (B[i] == MOD) {
            for (; j < n;j++) {
                if (B[j] == MOD && j > i) {
                    ll lc = lcm(A[i], A[j]);
                    B[i] = lc / A[i];
                    B[j] = -lc / A[j];
                    // dbg(i, j);
                    break;
                }
            }
        }
    }
    int sm = 0;
    for (int i = 0; i < n; i++) {
        cout << B[i] << " ";
        sm += (A[i] * B[i]);
    }
    cout << endl;
    // dbg(sm);
}


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    int _ = 1;
    // int __ = 1;
    clock_t z = clock();
    cin >> _;

    while (_--) {
        // cout << "Case #" << __++ << ": ";
        testcase();
        // dbg("~~~~~~~~~~~~~");
    }

    cerr << endl
        << "Run Time: " << ((double)(clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
 *   (= ._.)
 *   / >  \>
 */
