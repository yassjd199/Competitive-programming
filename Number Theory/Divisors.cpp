/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/1033/problem/D
 * Approach: Detect perfect fourth, cube, and square roots. Split remaining
 *           semiprimes by GCD with another input; count unresolved distinct
 *           pairs by their frequencies.
 * Time complexity: O(n^2 log A)
 * Space complexity: O(n)
 * Similar problems in this repo:
 * - Number Theory/FACT0 - Integer Factorization (15 digits).cpp: both infer
 *   prime factors from integer values and exponent products.
 * - Number Theory/Almost All Divisors.cpp: both derive divisor counts from
 *   prime exponents.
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

typedef pair<int , int> pii;
typedef pair<long long , long long> pll;
typedef vector<int> vii;
typedef vector<long long> vll;

double eps = std::numeric_limits<double>::epsilon( );
#define f first
#define s second
#define pb push_back
#define endl '\n'
#define ll long long int
#define ull unsigned long long int

const int dx[4] = { 0, 0, -1, 1 } , dy[4] = { -1, 1, 0, 0 };
const int N = 1e6 + 1 , M = 30 , MOD = 998244353;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

template <typename T>
using Set = tree<T , null_type , less<T> , rb_tree_tag , tree_order_statistics_node_update>;
template <typename K , typename V>
using Map = tree<K , V , less<K> , rb_tree_tag , tree_order_statistics_node_update>;

using u128 = __uint128_t;

ull rt(ull x , int k) {
    ull r = (k == 2) ? (ull)sqrtl(x) : (k == 3) ? (ull)cbrtl(x) : (ull)sqrtl(sqrtl(x));
    for (ull d = (r > 1 ? r - 1 : 1); d <= r + 1; ++d) {
        u128 p = 1;
        for (int i = 0; i < k; ++i) p *= d;
        if (p == x) return d;
    }
    return 0;
}

void testcase( ) {
    int n;
    cin >> n;
    vector<ull> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    map<ull , int> fr , doubles;
    vector<ull> rem;

    for (ull x : a) {
        if (ull r = rt(x , 4)) fr[r] += 4;
        else if (ull r = rt(x , 3)) fr[r] += 3;
        else if (ull r = rt(x , 2)) fr[r] += 2;
        else rem.pb(x);
    }

    for (ull x : rem) {
        ull g = 1;
        for (ull y : a) {
            if (x != y) {
                ull d = gcd(x , y);
                if (d > 1) {
                    g = d;
                    break;
                }
            }
        }
        if (g > 1) {
            fr[g]++;
            fr[x / g]++;
        }
        else {
            doubles[x]++;
        }
    }

    ull ans = 1;
    for (auto [p , e] : fr) {
        ans = (ans * (e + 1)) % MOD;
    }
    for (auto [x , c] : doubles) {
        ans = (ans * (c + 1)) % MOD;
        ans = (ans * (c + 1)) % MOD;
    }

    cout << ans << endl << flush;
}

int main( ) {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int _ = 1;
    clock_t z = clock( );

    while (_--) {
        testcase( );
    }

    cerr << endl << "Run Time: " << ((double)(clock( ) - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}
