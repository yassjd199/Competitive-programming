// Author: yassjd199
//https://codeforces.com/contest/1504/problem/B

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
    string A; cin >> A;
    string B; cin >> B;
    vii p(n + 1);
    vii eq(n + 1);
    int inv = 0;
    for (int i = 1; i <= n;i++) {
        eq[i] = eq[i - 1] + (A[i - 1] == '1' ? 1 : -1);
    }
    for (int i = n - 1; i >= 0; i--) {
        if (inv) {
            if (A[i] == B[i]) {
                if (!eq[i + 1]) {
                    p[0] ++, p[i + 1]--;
                    inv ^= 1;
                }
            }
        }
        else {
            if (A[i] != B[i]) {
                if (!eq[i + 1]) {
                    p[0] ++, p[i + 1]--;

                    inv ^= 1;
                }
            }

        }
    }
    p[0] &= 1;
    for (int i = 1; i < n;i++) p[i] += p[i - 1], p[i] &= 1;
    for (int i = 0; i < n;i++) {
        if (p[i]) {
            if (A[i] == '1') A[i] = '0';
            else A[i] = '1';
        }
        if (A[i] != B[i]) {
            cout << "NO" << endl;
            return;
        }

    }
    cout << "YES" << endl;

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
