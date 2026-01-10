/**
 * Author: yassjd199
 * https://codeforces.com/contest/1534/problem/C
 *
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
struct DSU {
    vector<ll> p , r;
    ll SetsCount;
    DSU(ll n) {
        p.resize(n + 1);
        r.resize(n + 1);
        for (int i = 0; i <= n; i++) p[i] = i , r[i] = 1;
        SetsCount = n;
    }
    ll find(ll e) {
        return e == p[e] ? e : p[e] = find(p[e]);
    }
    void merg(ll a , ll b) {
        a = find(a) , b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a , b);
        SetsCount--;
        p[b] = a;
        r[a] += r[b];
        r[b] = 0ll;
    }
    bool same(ll a , ll b) {
        return find(a) == find(b);
    }
    ll rnk(ll x) {
        x = find(x);
        return r[x];
    }
    ll size() {
        return SetsCount;
    }
};
ll mod_exp(ll b , ll p , ll m = MOD) {
    ll x = 1;
    while (p) {
        if (p & 1)
            x = (x * b) % m;
        b = (b * b) % m;
        p = p >> 1;
    }
    return x;
}

void testcase() {
    int n; cin >> n;
    DSU dsu(n);
    vector<vii> G(2 , vii(n));
    for (int i = 0; i < n; i++) {
        cin >> G[0][i];
    }
    for (int i = 0; i < n; i++) {
        cin >> G[1][i];
    }
    for (int i = 0; i < n; i++) {
        dsu.merg(G[0][i] , G[1][i]);
    }
    cout << mod_exp(2 , dsu.size() * 1LL) << endl;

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
    }

    cerr << endl << "Run Time: " << ((double) (clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
 *   (= ._.)
 *   / >  \>
 */