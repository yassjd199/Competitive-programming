/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/1335/problem/E2
 * Approach: Build prefix counts, then for each outer value and suffix count
 *           binary search the earliest prefix that supplies the same count.
 * Time complexity: O(MX * n + n log n) per test case, where MX <= 27
 * Space complexity: O(MX * n)
 * Similar problems in this repo:
 * - BinarySearch/Three Blocks Palindrome (easy version).cpp: solves the same
 *   problem by directly enumerating the middle interval. https://codeforces.com/contest/1335/problem/E1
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


void testcase() {
    int n; cin >> n;
    vii A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    int MX = *max_element(all(A)) + 1;
    int ans = 0;
    vector<vii> P(MX , vii(n + 1));
    auto F = [&n , &P , &MX](int cnt , int indx , int a)->int {
        int l = 1 , r = indx - 1 , ret = -1;
        while (l <= r) {
            int m = (l + r) / 2;
            if (P[a][m] >= cnt) {
                ret = m;
                r = m - 1;
            }
            else l = m + 1;
        }
        return ret;

    };
    // vector<vii> pos(MX , vii(n + 1 , -1));
    for (int i = 1; i < MX; i++) {
        // pos[i][0] = 0;
        for (int j = 1; j <= n; j++) {
            P[i][j] = P[i][j - 1] + (A[j - 1] == i);
            // if (pos[i][P[i][j]] == -1) pos[i][P[i][j]] = j;
        }
        ans = max(ans , P[i][n]);
    }

    for (int i = n; i >= 1; i--) {
        int cnt = P[A[i - 1]][n] - P[A[i - 1]][i - 1];
        // int j = pos[A[i - 1]][cnt];
        int j = F(cnt , i , A[i - 1]);
        int mid = 0;
        if (j != -1) {
            for (int k = 1; k < MX; k++) {
                ans = max(ans , 2 * cnt + P[k][i - 1] - P[k][j]);
                mid = max(mid , P[k][i - 1] - P[k][j]);
            }
        }
        // dbg(i , j , cnt , mid , ans);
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
    cin >> _;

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
