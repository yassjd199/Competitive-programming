/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/628/problem/D
 *
 * Approach:
 * Use digit DP over the position, current remainder, and tightness to both
 * bounds. Enforce the required digit by position and precompute powers of 10
 * modulo m for the remainder transitions.
 *
 * Complexity: O(n * m) time and O(n * m) space.
 *
 * Similar problems in this repo:
 * - Dynamic Programming/Classy Numbers.java: digit DP over a bound with a tight flag.
 *   https://codeforces.com/contest/1036/problem/C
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
typedef pair<int , int> pii; typedef pair<long long , long long> pll; typedef vector<int> vii; typedef vector<long long> vll;
double eps = std::numeric_limits<double>::epsilon( );
#define f first
#define s second
#define pb push_back
#define endl '\n'
#define ll long long int
#define ull unsigned long long int
const int dx[4] = { 0, 0, -1, 1 } , dy[4] = { -1, 1, 0, 0 };
// const int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1}, dy[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
const int N = 1e6 + 1 , M = 30 , MOD = 1e9 + 7;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
template <typename T>
using Set = tree<T , null_type , less<T> , rb_tree_tag , tree_order_statistics_node_update>;
template <typename K , typename V>
using Map = tree<K , V , less<K> , rb_tree_tag , tree_order_statistics_node_update>;


string a , b;
int d , m;

ll mod_exp(ll b , ll p , ll m = MOD) {
    ll x = 1;
    while (p) {
        if (p & 1)
            x = (x * b) % m;
        b = (b * b) % m;
        p = p >> 1;
    }
    return x;
}

int dp[2001][2001][2][2] , len_r;
int p10[2001];
int f(int i , int rest , int up , int down) {
    if (i >= len_r) {
        return rest == 0;
    }
    int& ret = dp[i][rest][up][down];
    if (~ret) return ret;
    ret = 0;
    int power = len_r - i - 1;
    int up_l = (up ? a[i] - '0' : 9);
    int down_l = (down ? b[i] - '0' : 0);
    for (int j = down_l; j <= up_l; j++) {
        if (i == 0 && j == 0) continue;
        if (i & 1) {
            if (j != d) continue;
        }
        else {
            if (j == d) continue;
        }
        int nextrest = (rest + 1LL * j * p10[power]) % m;
        int nextup = (up && (j == up_l));
        int nextdown = (down && (j == down_l));
        ret += f(i + 1 , nextrest , nextup , nextdown) % MOD;
        ret %= MOD;
    }
    return ret % MOD;

}




void testcase( ) {
    cin >> m >> d;
    cin >> b >> a;
    len_r = a.size( );
    p10[0] = 1 % m;
    for (int i = 1; i < len_r; i++) p10[i] = 1LL * p10[i - 1] * 10 % m;
    memset(dp , -1 , sizeof(dp));
    cout << f(0 , 0 , 1 , 1);
}

int main( ) {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    int _ = 1;
    // int __ = 1;
    clock_t z = clock( );
    // cin >> _;

    while (_--) {
        // cout << "Case #" << __++ << ": ";
        testcase( );
    }

    cerr << endl << "Run Time: " << ((double)(clock( ) - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
*   (= ._.)
*   / >  \>
*/