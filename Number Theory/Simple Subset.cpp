/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/665/problem/D
 * Approach: Use a sieve to find a largest subset made of all available ones
 *           and at most one other value, or a prime-sum pair when there are
 *           fewer than two ones.
 * Time complexity: O(MX log log MX + n^2), where MX = 10^7
 * Space complexity: O(MX + n)
 * Similar problems in this repo:
 * - Number Theory/Skibidus and Capping.cpp: uses a sieve to identify
 *   prime-based pairs while counting valid pairs.
 *   https://codeforces.com/contest/2065/problem/G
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


const int MX = 10000000;
int prime[MX + 1]; // for getting primes up to MX;
void Sieve( ) {
    prime[1] = prime[0] = 0;
    prime[2] = 1;
    for (int i = 3; i <= MX; i += 2) {
        prime[i] = 1;
    }
    for (ll i = 3; i <= MX; i++)
        if (prime[i])
            for (ll j = i * i; j <= MX; j = j + i)
                prime[j] = 0;

}


void testcase( ) {
    int n; cin >> n;
    vii a(n);
    for (auto& x : a) cin >> x;
    sort(all(a));
    int one = count(all(a) , 1);
    a.erase(unique(all(a)) , a.end( ));
    n = a.size( );
    if (one >= 2) {
        for (int i = 1; i < n; i++) {
            if (prime[1 + a[i]]) {
                cout << one + 1 << "\n";
                for (int k = 0; k < one; k++) {
                    cout << 1 << " ";
                }
                cout << a[i];
                return;
            }
        }
        cout << one << "\n";
        for (int k = 0; k < one; k++) {
            cout << 1 << " ";
        }
        return;
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (prime[a[i] + a[j]]) {
                cout << 2 << '\n' << a[i] << " " << a[j];
                return;
            }
        }
    }

    cout << 1 << " \n" << a[0];




}

int main( ) {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    int _ = 1;
    // int __ = 1;
    Sieve( );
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