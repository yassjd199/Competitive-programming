/**
 * Author: yassjd199
 * https://codeforces.com/contest/1407/problem/D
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


// from evrey position we can jump to its neareast (biggest/smallest) values to the left or right
// the rest is just simple dp 
void testcase() {
    int n; cin >> n;
    vii H(n);
    for (auto& x : H) cin >> x;
    vii smallLeft(n , -1) , bigLeft(n , -1) , smallRight(n , n) , bigRight(n , n);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        while (!st.empty() && (H[i] >= H[st.top()])) {
            bigRight[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = 0; i < n; i++) {
        while (!st.empty() && (H[i] <= H[st.top()])) {
            smallRight[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }

    while (!st.empty()) st.pop();
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && (H[i] <= H[st.top()])) {
            smallLeft[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && (H[i] >= H[st.top()])) {
            bigLeft[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }

    vii dp(n , n + 1);
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        if (i > 0) dp[i] = min(dp[i] , dp[i - 1] + 1);
        if (smallLeft[i] != -1) dp[i] = min(dp[i] , 1 + dp[smallLeft[i]]);
        if (bigLeft[i] != -1) dp[i] = min(dp[i] , 1 + dp[bigLeft[i]]);
        if (smallRight[i] < n) dp[smallRight[i]] = min(dp[smallRight[i]] , 1 + dp[i]);
        if (bigRight[i] < n) dp[bigRight[i]] = min(dp[bigRight[i]] , 1 + dp[i]);
    }
    // dbg(dp);
    cout << dp[n - 1];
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