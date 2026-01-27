/**
 * Author: yassjd199
 * https://codeforces.com/contest/892/problem/C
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
struct SparseTable {
    int n , m;
    vector<vector<int>> sp;
    int merg(int l , int r) {
        // change operation here ;
        return __gcd(l , r);
    }
    SparseTable(int _n) {
        n = _n;
        m = (int) log2(n) + 2;
        sp.resize(n , vector<int>(m));
    }
    void build(vector<int>& v) {
        for (int i = 0; i < n; i++) sp[i][0] = v[i];
        for (int j = 1; j < m; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                sp[i][j] = merg(sp[i][j - 1] , sp[i + (1 << (j - 1))][j - 1]);
    }
    int query(int l , int r) {
        // if(l>n) return 0;
        if (r - l + 1 == 0) return 0;
        int x = (int) log2(r - l + 1);
        return merg(sp[l][x] , sp[r - (1 << x) + 1][x]);
    }
};


// Once u have a one made by some segment of min length , u can use n-1 steps to turn all the others to 1


void testcase() {
    int n; cin >> n;
    vii A(n);
    for (auto& x : A) cin >> x;
    SparseTable sp(n);
    sp.build(A);
    if (sp.query(0 , n - 1) ^ 1) {
        cout << -1 << endl;
        return;
    }
    int x = count(all(A) , 1);
    if (x) {
        cout << n - x << endl;
        return;
    }
    int len = MOD;
    for (int l = 0; l < n; l++) {
        for (int r = l + 1; r < n; r++) {
            x = sp.query(l , r);
            if (x == 1) {
                len = min(len , r - l);
            }
        }
    }
    cout << len + n - 1 << endl;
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