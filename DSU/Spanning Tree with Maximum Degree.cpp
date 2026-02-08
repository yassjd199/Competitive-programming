/**
 * Author: yassjd199
 * https://codeforces.com/contest/1133/problem/F1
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
// basic greedy try to add the nodes with higest degree first
// ps: dont miss understand the problem like me , ur goal is to maximize the maximum degree of one node , not the sum of all degrees of the Mst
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

void testcase() {
    int n , m; cin >> n >> m;
    vii deg(n + 1);
    vii adj[n + 1];
    vector<pii> V;
    for (int i = 0; i < m; i++) {
        int a , b; cin >> a >> b;
        deg[a]++;
        deg[b]++;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    for (int i = 1; i <= n; i++) {
        V.emplace_back(deg[i] , i);
    }
    sort(rall(V));
    DSU dsu(n + 1);

    for (auto el : V) {
        int a = el.s;
        for (auto b : adj[a]) {
            if (!dsu.same(a , b)) {
                cout << a << " " << b << endl;
                dsu.merg(a , b);
            }
        }
    }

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