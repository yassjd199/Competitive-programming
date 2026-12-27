/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/762/problem/C
 * Approach: Greedily match the longest possible prefix and suffix of B in A.
 *           For each split, binary search the earliest suffix that can follow
 *           the matched prefix and minimize the deleted substring length.
 * Time complexity: O(|A| + |B| log |B|)
 * Space complexity: O(|B|)
 * Similar problems in this repo:
 * - Two_pointers/D2. Remove the Substring (hard version).java: uses matched
 *   prefix and suffix positions to optimize a contiguous substring removal.
 *   https://codeforces.com/contest/1203/problem/D2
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



vector<vii> v;
int a , b;
string A , B;
void testcase( ) {
    cin >> A >> B;
    a = A.size( ) , b = B.size( );

    vii p(b + 1 , a) , s(b + 1 , -1);
    p[0] = -1 , s[b] = a;
    for (int i = 0 , j = 0; i < a && j < b; i++) {
        if (B[j] == A[i]) {
            p[j + 1] = i;
            j++;
        }
    }

    for (int j = b - 1 , i = a - 1; i >= 0 && j >= 0; i--) {
        if (B[j] == A[i]) {
            s[j] = i;
            j--;
        }
    }
    dbg(p , s);
    int ans = b;
    int x = -1 , y = b;
    for (int i = 0; i < b && p[i] != a; i++) {

        int pos = upper_bound(all(s) , p[i]) - s.begin( );
        // dbg(i ,pos);
        if (pos < 0 || pos > s.size( )) continue;
        if (pos - i + 1 < ans) {
            ans = pos - i + 1;
            x = i - 1 , y = pos;
        }
    }
    // dbg(x , y);

    if (ans == b) {
        cout << '-';
    }
    else {
        for (int i = 0; i <= x; i++) {
            cout << B[i];
        }
        for (int j = y; j < b; j++) {
            cout << B[j];
        }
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
