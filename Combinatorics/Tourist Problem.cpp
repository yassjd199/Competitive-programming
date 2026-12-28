/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/340/problem/C
 * Approach: Sum the total distance over all n! routes, then divide by n!.
 *           For each unordered pair (i,j), there are 2(n-1)! routes where
 *           they are consecutive, contributing 2(n-1)!*|A[i]-A[j]|. Each
 *           destination is first in (n-1)! routes, contributing
 *           (n-1)!*A[i]. Thus the average is
 *           (2*sum_{i<j}|A[i]-A[j]| + sum_i A[i])/n.
 *           After sorting, accumulate each A[i]'s distance to all previous
 *           values as i*A[i]-prefix, giving the pairwise sum in one scan.
 * Time complexity: O(n log n)
 * Space complexity: O(n)
 * Similar problems in this repo:
 * - No strong match found.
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

void testcase( ) {
    ll n; cin >> n;
    vll A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }
    ll sm = 0LL;
    // forumla :(2(n-1)(n-2)! Si(Sj(abs(A[i] - A[j]))) (i:1 ->n)(j:1->i) + (n-1)!*Si(A[i]))/n! (then just simplfy it) ;
    sort(all(A));
    ll p = 0LL;
    for (ll i = 0; i < n; i++) {
        sm += i * A[i] - p;
        p += A[i];
    }
    sm <<= 1;
    sm += p;

    p = gcd(sm , n);

    cout << sm / p << " " << n / p;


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
