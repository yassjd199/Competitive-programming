/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/1671/problem/C
 * Approach: Sort prices and build prefix sums. For each affordable prefix,
 *           count how many days it can be bought as the budget grows daily.
 * Time complexity: O(n log n) per test case
 * Space complexity: O(n)
 * Similar problems in this repo:
 * - No strong match found.
 */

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

struct BIT {
    int n;
    vll fn;
    BIT(int n) {
        this->n = n;
        fn.resize(n + 1);
    }
    void inc(int x, ll val) { for (;x <= n;x += x & (-x)) fn[x] += val; }
    ll query(int x) { ll res = 0ll;for (;x;x -= x & (-x)) res += fn[x];return res; }
    ll query(int l, int r) { return l == 0 ? query(r) : query(r) - query(l - 1); }
};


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




void testcase() {
    // how many times each prefix can be bought ? 
    int n; cin >> n;
    ll x;cin >> x;
    vll A(n);
    for (auto& x : A) cin >> x;
    sort(all(A));
    vll P(n + 1);
    for (int i = 1; i <= n;i++) P[i] = P[i - 1] + A[i - 1];

    ll ans = 0LL;
    for (ll i = 1; i <= n; i++) {
        if (P[i] > x) break;
        ll t = (x - P[i]) / i + 1;
        ans += t;
    }
    cout << ans << endl;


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
