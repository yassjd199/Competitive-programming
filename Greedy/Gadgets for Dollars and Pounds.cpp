/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/609/problem/D
 *
 * Approach:
 * Sort gadgets separately by currency cost. For each candidate day, find the
 * minimum exchange rate seen so far for each currency, then greedily merge the
 * two lists by converted price. Binary search for the first day when the k
 * cheapest gadgets fit the budget.
 *
 * Complexity: O((n + m) log n + m log m) time and O(n + m) space.
 *
 * Similar problems in this repo:
 * - Greedy/Red and Green Apples.cpp: selecting items across categories.
 *   https://atcoder.jp/contests/abc160/tasks/abc160_e
 * - BinarySearch/The Delivery Dilemma.java: binary search on feasibility.
 *   https://codeforces.com/contest/1443/problem/C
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
    vector<pll> dollar , bound;
    for (int i = 0; i < m; i++) {
        int t; ll c;
        cin >> t >> c;
        if (t == 1) dollar.emplace_back(c , i + 1);
        else bound.emplace_back(c , i + 1);
    }
    sort(all(dollar));
    sort(all(bound));
    auto can = [&A , &dollar , &bound , &B , &n , &m , &k , &S] (int day) -> bool {
        int have = 0;
        ll s = S;
        ll mn_dollar = 1e18 , mn_bound = 1e18;
        for (int i = 0; i < day; i++) {
            mn_dollar = min(mn_dollar , A[i]);
            mn_bound = min(mn_bound , B[i]);
        }
        int i = 0 , j = 0;
        for (; i < dollar.size( ) && j < bound.size( );) {
            ll cost1 = mn_dollar * dollar[i].first , cost2 = mn_bound * bound[j].first;
            if (cost1 < cost2) {
                if (s >= cost1) {
                    s -= cost1;
                    have++;
                    i++;
                }
                else return have >= k;
            }
            else {
                if (s >= cost2) {
                    s -= cost2;
                    have++;
                    j++;
                }
                else return have >= k;

            }
        }
        while (i < dollar.size( )) {
            ll cost = mn_dollar * dollar[i].first;
            if (s >= cost) {
                s -= cost;
                have++;
                i++;
            }
            else return have >= k;
        }
        while (j < bound.size( )) {
            ll cost = mn_bound * bound[j].first;
            if (s >= cost) {
                s -= cost;
                have++;
                j++;
            }
            else return have >= k;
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

    int i = 0 , j = 0;
    for (; i < dollar.size( ) && j < bound.size( );) {
        ll cost1 = mn_dollar * dollar[i].first , cost2 = mn_bound * bound[j].first;
        if (cost1 < cost2) {
            if (S >= cost1) {
                S -= cost1;
                cout << dollar[i].second << " " << day1 + 1 << '\n';
                gdts++;
                if (gdts >= k) break;
                i++;
            }
            else break;
        }
        else {
            if (S >= cost2) {
                S -= cost2;
                cout << bound[j].second << " " << day2 + 1 << '\n';
                gdts++;
                if (gdts >= k) break;
                j++;
            }
            else break;

        }
    }
    if (gdts >= k) return;
    while (i < dollar.size( )) {
        ll cost = mn_dollar * dollar[i].first;
        if (S >= cost) {
            S -= cost;
            cout << dollar[i].second << " " << day1 + 1 << '\n';
            gdts++;
            if (gdts >= k) break;
            i++;
        }
        else break;
    }
    if (gdts >= k) return;
    while (j < bound.size( )) {
        ll cost = mn_bound * bound[j].first;
        if (S >= cost) {
            S -= cost;
            cout << bound[j].second << " " << day2 + 1 << '\n';
            gdts++;
            if (gdts >= k) break;
            j++;
        }
        else break;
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
