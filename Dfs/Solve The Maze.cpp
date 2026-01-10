/**
 * Author: yassjd199
 * https://codeforces.com/contest/1365/problem/D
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

// ok lets say that some bad person have an empty square adjacent to him, then it should be blocked because :
//case one some Good person need to pass from there then the bad person will follow its exact path (so that square should not be used)
//Case two: no Good person will use that square so block it anyway
//finally check if there is one connected comp that contains all the square with good persons and also contain the squere(n,m) 
int n , m;
bool ok(int i , int j) {
    return i >= 0 && i < n && j >= 0 && j < m;
}
int ct;
vector<string> G;
bool vis[51][51];
void dfs(int i , int j) {
    if (vis[i][j] || G[i][j] == '#') return;
    vis[i][j] = 1;
    if (G[i][j] == 'G') ct--;
    if (G[i][j] == 'B') ct = MOD; // set ct to a big number so it cannot be zero anyway 
    for (int k = 0; k < 4; k++) {
        int x = i + dx[k] , y = j + dy[k];
        if (!ok(x , y)) continue;
        dfs(x , y);
    }
}
void testcase() {
    G.clear();
    cin >> n >> m;
    G.resize(n);
    ct = 0;
    for (int i = 0; i < n; i++) {
        cin >> G[i];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            vis[i][j] = 0;
            ct += (G[i][j] == 'G');
            if (G[i][j] == 'B') {
                for (int k = 0; k < 4; k++) {
                    int x = i + dx[k] , y = j + dy[k];
                    if (!ok(x , y)) continue;
                    if (G[x][y] == '.') G[x][y] = '#';
                }
            }
        }
    }
    // dbg(G);
    dfs(n - 1 , m - 1);

    cout << (ct ? "No" : "Yes") << endl;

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