/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/1530/problem/C
 * Approach: Sort both score lists, then binary search the minimum number of
 *           added 100-point scores needed for the first player to catch up.
 * Time complexity: O(n log n) per test case
 * Space complexity: O(n)
 * Similar problems in this repo:
 * - No strong match found.
 */

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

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
double eps = std::numeric_limits<double>::epsilon();
#define f first
#define s second
#define pb push_back
#define endl '\n'
#define ll long long int
#define ull unsigned long long int
const int dx[4] = { 0,0,-1,1 } , dy[4] = { -1,1,0,0 };
const int N = 1e6 + 1 , M = 30 , MOD = 1e9 + 7;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
template <typename T>
using Set = tree<T , null_type , less<T> , rb_tree_tag , tree_order_statistics_node_update>;
template <typename K , typename V>
using Map = tree<K , V , less<K> , rb_tree_tag , tree_order_statistics_node_update>;


void testcase() {
    int n; cin >> n;
    vii A(n) , B(n);
    for (auto& x : A) cin >> x;
    for (auto& x : B) cin >> x;

    sort(rall(A));
    sort(rall(B));
    auto OK = [&A , &B , &n](int x)->bool {
        int n1 = n + x;
        ll b = 0;
        int tot = n1 - (n1 / 4);
        for (int i = 0; i < min(tot , n); i++) b += B[i];
        ll a = min(x , tot) * 100;
        tot = max(0 , tot - x);
        // dbg(x , tot , a , b);
        for (int i = 0; i < tot; i++) a += A[i];
        return a >= b;
    };

    int l = 0 , r = n + 1 , ans = 0;
    while (l <= r) {
        int m = (l + r) / 2;
        if (OK(m)) {
            ans = m;
            r = m - 1;
        }
        else l = m + 1;
    }
    cout << ans << endl;



}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int _ = 1;
    cin >> _;

    clock_t z = clock();
    while (_--) {
        testcase();
        // dbg("~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    }

    cerr << endl << "Run Time: " << ((double) (clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
 *   (= ._.)
 *   / >  \>
 */
