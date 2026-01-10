
// Author: yassjd199
// https://codeforces.com/contest/1679/problem/C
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
    int n, q; cin >> n >> q;
    BIT X(n), Y(n);
    vll frX(n + 1), frY(n + 1);
    while (q--) {
        int typ; cin >> typ;
        if (typ == 1) {
            int x, y;cin >> x >> y;
            if (!frX[x])
                X.inc(x, 1);
            frX[x]++;
            if (!frY[y])
                Y.inc(y, 1);
            frY[y]++;
        }
        else if (typ == 2) {
            int x, y;cin >> x >> y;
            if (frX[x] == 1)
                X.inc(x, -1);
            frX[x]--;
            if (frY[y] == 1)
                Y.inc(y, -1);
            frY[y]--;
        }
        else {
            int x1, y1, x2, y2;
            if (n == 1) {
                cout << (frX[1] ? "Yes" : "No") << endl;
                continue;
            }
            cin >> x1 >> y1 >> x2 >> y2;
            cout << (((X.query(x1, x2) == x2 - x1 + 1) || (Y.query(y1, y2) == y2 - y1 + 1)) ? "Yes" : "No") << endl;
        }
    }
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
    // cin >> _;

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
