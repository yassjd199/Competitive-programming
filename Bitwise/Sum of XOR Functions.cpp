/**
 * Author: yassjd199
 * https://codeforces.com/contest/1879/problem/D
 *
 */

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
 // namespace __DEBUG_UTIL__
#ifndef ONLINE_JUDGE
#include "debugTemplate.h"
#define dbg(...)                                            \
        std::cerr << __DEBUG_UTIL__::outer << __LINE__ << ": [", \
            __DEBUG_UTIL__::printer(#__VA_ARGS__, __VA_ARGS__)
#define dbgArr(...)                                         \
        std::cerr << __DEBUG_UTIL__::outer << __LINE__ << ": [", \
            __DEBUG_UTIL__::printer(#__VA_ARGS__, __VA_ARGS__)
#else
#define dbg(...)
#define dbgArr(...)
#endif

using namespace __gnu_pbds;
using namespace std;

typedef pair<int , int> pii;
typedef pair<long long , long long> pll;
typedef vector<int> vii;
typedef vector<long long> vll;

double eps = std::numeric_limits<double>::epsilon();

#define f first
#define s second
#define pb push_back
#define endl '\n'
#define ll long long int
#define ull unsigned long long int

const int dx[4] = { 0, 0, -1, 1 };
const int dy[4] = { -1, 1, 0, 0 };
// const int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1}, dy[8] = {-1, 1, 0, 0, -1, 1, -1, 1};

const int N = 1e6 + 1;
const int M = 30;
const int MOD = 998244353;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

template <typename T>
using Set = tree<T , null_type , less<T> , rb_tree_tag , tree_order_statistics_node_update>;

template <typename K , typename V>
using Map = tree<K , V , less<K> , rb_tree_tag , tree_order_statistics_node_update>;

int add(int a , int b , int mod = MOD) {
    b = (b + mod) % mod;
    return (a + b) % mod;
}

int mul(int a , int b , int mod = MOD) {
    return 1LL * a * b % mod;
}

void testcase() {
    int n;
    cin >> n;
    vii A(n);
    for (auto& x : A) cin >> x;


    vii P(n + 1);
    for (int i = 1; i <= n; i++) P[i] = P[i - 1] ^ A[i - 1];

    // dbg(P);
    vii cntrb0(35) , cntrb1(35);
    vii bitFr0(35) , bitFr1(35);

    int ans = 0LL;

    for (int r = 0; r <= n; r++) {
        for (int bit = 34; bit >= 0; bit--) {
            if (P[r] & (1LL << bit)) {
                int pw = (1LL << bit) % MOD;
                int u = add(mul(r , bitFr0[bit]) , -cntrb0[bit]);
                ans = add(ans , mul(pw , u));
                bitFr1[bit] = add(bitFr1[bit] , 1);
                cntrb1[bit] = add(cntrb1[bit] , r);

            }
            else {
                int pw = (1LL << bit) % MOD;
                int u = add(mul(r , bitFr1[bit]) , -cntrb1[bit]);
                ans = add(ans , mul(pw , u));
                bitFr0[bit] = add(bitFr0[bit] , 1);
                cntrb0[bit] = add(cntrb0[bit] , r);

            }
        }
        // dbg(ans);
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
    // cin >> _;

    while (_--) {
        // cout << "Case #" << __++ << ": ";
        testcase();
    }

    cerr << endl << "Run Time: " << ((double) (clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
*   (= ._.)
*   / >  \>
*/