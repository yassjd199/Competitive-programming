/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/609/problem/D
 *
 * Approach:
 * Binary search the earliest day when buying k gadgets is affordable. For each
 * candidate day, use the minimum exchange rates seen so far to price all gadgets
 * and select the k cheapest. Then print those gadgets and their purchase days.
 *
 * Complexity: O(m log m log n) time and O(m) extra space.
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
typedef pair<int , int> pii; typedef pair<long long , long long> pll; typedef vector<int> vii; typedef vector<long long> vll;
double eps = std::numeric_limits<double>::epsilon( );
#define f first
#define s seconiiid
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





void testcase( ) {
    int n , m , k; ll S; cin >> n >> m >> k >> S;
    ll A[n] , B[n];
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> B[i];
    }
    vector<pii> G;
    for (int i = 0; i < m; i++) {
        int t; ll c;
        cin >> t >> c;
        G.emplace_back(c , t);
    }
    auto can = [&A , &G , &B , &n , &m , &k , &S] (int day) -> bool {
        int have = 0;
        ll s = S;
        ll mn_dollar = 1e18 , mn_bound = 1e18;
        for (int i = 0; i < day; i++) {
            mn_dollar = min(mn_dollar , A[i]);
            mn_bound = min(mn_bound , B[i]);
        }

        priority_queue<ll> pq;
        for (int i = 0; i < m; i++) {

            ll cost = G[i].first * mn_bound;
            if (G[i].second == 1) cost = G[i].first * mn_dollar;
            pq.push(-cost);
        }
        while (!pq.empty( )) {
            ll v = pq.top( );
            pq.pop( );
            if (s + v >= 0) {
                s += v;
                have++;
                if (have >= k) return 1;
                continue;
            }
            return 0;
        }
        return have >= k;

    };

    int l = 1 , r = n , ans = -1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (can(m)) {
            ans = m;
            r = m - 1;
        }
        else {
            l = m + 1;
        }
    }
    cout << ans << '\n';
    if (ans == -1) return;
    ll mn_dollar = 1e18 , mn_bound = 1e18;
    int gdts = 0;
    ll day1 = -1 , day2 = -1;
    for (int i = 0; i < ans; i++) {
        if (mn_dollar > A[i]) {
            day1 = i;
            mn_dollar = A[i];
        }
        if (mn_bound > B[i]) {
            day2 = i;
            mn_bound = B[i];
        }
    }
    priority_queue<tuple<ll , int , int>> pq;

    for (int i = 0; i < m; i++) {
        ll cost = mn_bound * G[i].first;
        int day = day2;
        if (G[i].second == 1) {
            day = day1;
            cost = mn_dollar * G[i].first;
        }
        pq.push({ -cost , day + 1, i + 1 });
    }
    while (!pq.empty( )) {
        auto [cost , day , index] = pq.top( );
        pq.pop( );
        if (S + cost >= 0) {
            S += cost;
            gdts++;
            cout << index << " " << day << "\n";
        }
        if (gdts >= k) break;
    }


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
