/**
 * Author: yassjd199
 * https://codeforces.com/contest/1513/problem/D
 *
 */

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

#ifndef ONLINE_JUDGE
#include "debugTemplate.h"
#include "a.h"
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
ll gcd(ll a , ll b) {
    return (b == 0) ? a : gcd(b , a % b);
}



// First we already have a upperbound for the answer, wa have a tree with weight (n-1)p,it is a  bomboo tree(very important to see that it works)
// now lets say that in range [l,r] min([l,r]) =gcd([l,r]) then we can make all the weights  in range [l,r] equal to mn if(mn <p) and that is all !
// No dsu nonsene is needed.

void testcase() {
    ll n , p;
    cin >> n >> p;

    vll A(n);
    for (auto& x : A) cin >> x;

    vector<bool> used(n); // used[i] = edge (i, i+1) is taken
    vector<pll> P;

    for (ll i = 0; i < n; i++) {
        P.emplace_back(A[i] , i);
    }

    sort(all(P));

    ll ans = p * (n - 1);

    for (auto [mn , idx] : P) {
        if (mn >= p) break;

        ll len = 0;

        // expand right
        int r = idx + 1;
        while (r < n && !used[r - 1] && (A[r] % mn == 0)) {
            used[r - 1] = true; // consume edge (r-1, r)
            len++;
            r++;
        }

        // expand left
        int l = idx - 1;
        while (l >= 0 && !used[l] && (A[l] % mn == 0)) {
            used[l] = true; // consume edge (l, l+1)
            len++;
            l--;
        }

        ans -= len * p;
        ans += len * mn;
    }

    cout << ans << endl;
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
        // dbg("~~~~~~~~~~~~~~~~");
    }

    cerr << endl << "Run Time: " << ((double) (clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
 *   (= ._.)
 *   / >  \>
 */