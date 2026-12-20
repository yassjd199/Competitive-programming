/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/632/problem/D
 *
 * Approach:
 * Count each input value up to m. For every distinct value, add its frequency
 * to all of its multiples, then choose the candidate with the largest count.
 * Output the original indices whose values divide that candidate.
 *
 * Complexity: O(n log n + m log m) time and O(n + m) space.
 *
 * Similar problems in this repo:
 * - Number Theory/Maximum GCD on Whiteboard.java: counts values by divisibility
 *   to choose a strong number-theoretic candidate.
 *   https://codeforces.com/contest/2156/problem/C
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

ll gcd(ll a , ll b) {
    return (b == 0) ? a : gcd(b , a % b);
}

ll lcm(ll a , ll b) {
    return a * (b / gcd(a , b));
}



void testcase( ) {
    int n , m;
    cin >> n >> m;
    vector<vii> fr(m + 1);
    vii a;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        if (x > m) continue;
        if (fr[x].empty( )) a.emplace_back(x);
        fr[x].emplace_back(i);

    }
    sort(all(a));
    // dbg(a);
    vii dp(m + 1);
    int l = 0 , len = 0;
    for (int i = 0; i < a.size( ); i++) {
        for (int j = a[i]; j <= m; j += a[i]) {
            // dbg(i , a[i] , j , fr[j].size( ));
            dp[j] += fr[a[i]].size( );
        }
    }
    for (int i = 1; i <= m; i++) {
        if (dp[i] > len) {
            len = dp[i];
            l = i;
        }
    }
    // dbg(dp);
    int lc = 1;
    vii ans;
    for (int i = 1; i * i <= l; i++) {
        if (l % i == 0) {
            if (!fr[i].empty( )) {
                for (auto& x : fr[i]) ans.emplace_back(x);
                lc = lcm(lc , i);
            }
            if (i * i != l && !fr[l / i].empty( )) {
                for (auto& x : fr[l / i]) ans.emplace_back(x);
                lc = lcm(lc , l / i);
            }
        }
    }

    cout << lc << ' ' << ans.size( ) << '\n';
    sort(all(ans));
    for (int& x : ans) cout << x + 1 << ' ';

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