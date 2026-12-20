/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/652/problem/D
 *
 * Approach:
 * Sort segments by right endpoint, coordinate-compress their endpoints, and
 * use a Fenwick tree to count previously seen left endpoints in the current
 * segment before adding its left endpoint.
 *
 * Complexity: O(n log n) time and O(n) space.
 *
 * Similar problems in this repo:
 * - Line sweep/Nested Segments.cpp: solves the same problem with an order-statistics set.
 *   https://codeforces.com/contest/652/problem/D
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
const int N = 4e5 + 1 , M = 30 , MOD = 1e9 + 7;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
template <typename T>
using Set = tree<T , null_type , less<T> , rb_tree_tag , tree_order_statistics_node_update>;
template <typename K , typename V>
using Map = tree<K , V , less<K> , rb_tree_tag , tree_order_statistics_node_update>;



// 1-indexed BIT
int fn[N];
void inc(int x , int val) {
    for (; x < N; x += x & (-x)) fn[x] += val;
}
int query(int x) {
    int res = 0ll;
    for (; x; x -= x & (-x)) res += fn[x];
    return res;
}
int query(int l , int r) {
    return l == 0 ? query(r) : query(r) - query(l - 1);
}


struct Compressor {
    vector<int>init;
    void compress(vector<int>& v) {
        sort(v.begin( ) , v.end( ));
        v.erase(unique(v.begin( ) , v.end( )) , v.end( ));
    }
    Compressor(vector<int>& v) {
        init = v;
        compress(init);
    }
    int index(int val) {
        return lower_bound(init.begin( ) , init.end( ) , val) - init.begin( );
    }
    int initVal(int idx) {
        return init[idx];
    }
};



void testcase( ) {

    int n; cin >> n;
    vector<tuple<int , int , int>> v;
    vector<int> tmp;
    for (int i = 0; i < n; i++) {
        int a , b; cin >> a >> b;
        tmp.emplace_back(a);
        tmp.emplace_back(b);
        v.emplace_back(b , a , i);
    }

    Compressor cmp(tmp);
    sort(all(v));
    vii ans(n);
    for (auto& [r , l , i] : v) {
        l = cmp.index(l) + 1 , r = cmp.index(r) + 1;
        ans[i] = query(l , r);
        inc(l , 1);
    }
    for (int& x : ans) {
        cout << x << '\n';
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