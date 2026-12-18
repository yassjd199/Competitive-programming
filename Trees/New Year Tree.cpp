/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/620/problem/E
 *
 * Approach:
 * Flatten each subtree into a contiguous Euler-tour range. Use a lazy segment
 * tree to assign colors and merge color bitmasks with bitwise OR; popcount gives
 * the number of distinct colors in a subtree.
 *
 * Complexity: O((n + q) log n) time and O(n) space.
 *
 * Similar problems in this repo:
 * - Trees/Tree Queries.java: uses DFS entry/exit times for tree queries.
 *   https://codeforces.com/contest/1328/problem/E
 * - Range quries/Data Structures Fan.cpp: uses lazy segment-tree range updates.
 *   https://codeforces.com/contest/1872/problem/E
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



ll st[4 * N] , lz[4 * N];
bool hasLz[4 * N];
ll a[N];
vll v;
int n;
ll merg(ll l , ll r) {
    return l | r;
}

void push(int cur , int s , int e) {
    if (hasLz[cur]) {
        st[cur] = lz[cur]; // change this ; 
        if (s != e) {
            lz[2 * cur + 1] = lz[cur];
            lz[2 * cur + 2] = lz[cur];
            hasLz[2 * cur + 1] = true;
            hasLz[2 * cur + 2] = true;
        }
        hasLz[cur] = false;
    }
}

void build(int cur = 0 , int s = 0 , int e = n - 1) {
    lz[cur] = 0ll;
    hasLz[cur] = false;
    if (s == e) {
        st[cur] = a[v[s] - 1];
        return;
    }
    int m = (s + e) >> 1;
    build(2 * cur + 1 , s , m);
    build(2 * cur + 2 , m + 1 , e);
    st[cur] = merg(st[2 * cur + 1] , st[2 * cur + 2]);
}

void upd_rng(int l , int r , ll val , int cur = 0 , int s = 0 , int e = n - 1) {
    push(cur , s , e);
    if (e < l || r < s) return;
    if (l <= s && e <= r) {
        lz[cur] = val;
        hasLz[cur] = true;
        push(cur , s , e);
        return;
    }
    int m = (s + e) >> 1;
    upd_rng(l , r , val , 2 * cur + 1 , s , m);
    upd_rng(l , r , val , 2 * cur + 2 , m + 1 , e);
    st[cur] = merg(st[2 * cur + 1] , st[2 * cur + 2]);
}

ll query(int l , int r , int cur = 0 , int s = 0 , int e = n - 1) {
    if (e < l || s > r) return 0ll;
    push(cur , s , e);
    if (s >= l && e <= r) {
        return st[cur];
    }
    int m = (s + e) >> 1;
    return merg(query(l , r , 2 * cur + 1 , s , m) , query(l , r , 2 * cur + 2 , m + 1 , e));
}

int Tin[N] , Tout[N] , t;
vii adj[N];


void dfs(int cur , int par) {
    Tin[cur] = ++t;
    for (auto x : adj[cur]) {
        if (x != par) dfs(x , cur);
    }
    Tout[cur] = t;
}



void testcase( ) {
    int q; cin >> n >> q;

    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        a[i] = (1ll << x);
    }
    for (int i = 0; i < n - 1; i++) {
        int a , b;  cin >> a >> b;
        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }
    t = -1;
    v.resize(n);
    dfs(1 , 0);
    for (int i = 0; i <= t + 1; i++) {
        v[Tin[i]] = i;
    }
    build( );
    while (q--) {
        int typ; cin >> typ;
        if (typ == 1) {
            int v , c; cin >> v >> c;
            upd_rng(Tin[v] , Tout[v] , (1ll << c));
        }
        else {
            int v; cin >> v;
            cout << __builtin_popcountll(query(Tin[v] , Tout[v])) << '\n';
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