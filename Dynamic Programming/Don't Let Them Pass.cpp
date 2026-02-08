/**
 * Author: yassjd199
 * https://codeforces.com/gym/104663/problem/C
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
const int MOD = 1e9 + 7;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

template <typename T>
using Set = tree<T , null_type , less<T> , rb_tree_tag , tree_order_statistics_node_update>;

template <typename K , typename V>
using Map = tree<K , V , less<K> , rb_tree_tag , tree_order_statistics_node_update>;

const int MX = 1001;
int n , m;
int pos[MX];
int Cost(int i , int j) {
    return abs(i - j);
}
int dp[MX][MX];
int Solve(int j , int prevPos) {
    if (j >= m) return 0;
    int& ret = dp[j][prevPos];
    if (~ret) return ret;

    ret = 1000000000;

    ret = min(ret , Cost(pos[j] , prevPos) + Solve(j + 1 , prevPos));
    if (prevPos + 1 < n)
        ret = min(ret , Cost(pos[j] , prevPos + 1) + Solve(j + 1 , prevPos + 1));
    if (prevPos - 1 >= 0)
        ret = min(ret , Cost(pos[j] , prevPos - 1) + Solve(j + 1 , prevPos - 1));

    return ret;

}
void testcase() {
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char x; cin >> x;
            if (x == '1') pos[j] = i;
        }
    }
    memset(dp , -1 , sizeof(dp));
    int ans = 1000000000;
    for (int i = 0; i < n; i++) {
        ans = min(ans , Cost(i , pos[0]) + Solve(1 , i));
    }
    cout << ans;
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