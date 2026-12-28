/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/300/problem/C
 * Approach: Enumerate sums that have only digits a and b, then for each
 *           sum solve x*a+(n-x)*b=S and add C(n,x) modulo 1e9+7.
 * Time complexity: O(n + MAXN)
 * Space complexity: O(MAXN + n)
 * Similar problems in this repo:
 * - No strong match found.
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
#include <iostream>
#include <vector>

namespace comb {


    constexpr int MAXN = 1000005; // Adjust based on problem constraints
    constexpr ll MOD = 1000000007LL; // Must be prime (or 998244353LL)

    ll fact[MAXN];
    ll invFact[MAXN];

    // Binary Exponentiation: (base^exp) % MOD in O(log exp)
    ll power(ll base , ll exp) {
        ll res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

    // Modular Inverse using Fermat's Little Theorem (requires prime MOD)
    ll modInverse(ll n) {
        return power(n , MOD - 2);
    }

    // Precompute factorials and inverse factorials in O(MAXN)
    void init( ) {
        fact[0] = 1;
        for (int i = 1; i < MAXN; ++i) {
            fact[i] = (fact[i - 1] * i) % MOD;
        }
        invFact[MAXN - 1] = modInverse(fact[MAXN - 1]);
        for (int i = MAXN - 2; i >= 0; --i) {
            invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
        }
    }

    // 1. Combinations: nCr = n! / (r! * (n - r)!)
    ll nCr(int n , int r) {
        if (r < 0 || r > n) return 0;
        return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
    }

    // 2. Permutations: nPr = n! / (n - r)!
    ll nPr(int n , int r) {
        if (r < 0 || r > n) return 0;
        return fact[n] * invFact[n - r] % MOD;
    }

    // 3. Stars and Bars (identical items n, distinct bins k)
    // Allows empty bins: x1 + ... + xk = n, xi >= 0
    ll starsAndBarsEmpty(int n , int k) {
        if (k <= 0) return (n == 0 ? 1 : 0);
        return nCr(n + k - 1 , k - 1);
    }

    // Non-empty bins: x1 + ... + xk = n, xi >= 1
    ll starsAndBarsNonEmpty(int n , int k) {
        if (n < k || k <= 0) return 0;
        return nCr(n - 1 , k - 1);
    }

    // 4. Catalan Numbers: C_n = (1 / (n + 1)) * (2n choose n)
    // Ensure MAXN >= 2 * n + 2
    ll catalan(int n) {
        if (n < 0) return 0;
        ll inv_n_plus_1 = invFact[n + 1] * fact[n] % MOD;
        return nCr(2 * n , n) * inv_n_plus_1 % MOD;
    }

    // 5. Multinomial Coefficient: n! / (k1! * k2! * ... * km!)
    ll multinomial(int n , const std::vector<int>& k) {
        ll res = fact[n];
        long long sum = 0;
        for (int x : k) {
            if (x < 0) return 0;
            res = (res * invFact[x]) % MOD;
            sum += x;
        }
        if (sum != n) return 0;
        return res;
    }

    // 6. Hockey-Stick Identity: sum_{i=r}^{n} C(i, r) = C(n + 1, r + 1)
    ll sum_nCr(int n , int r) {
        if (n < r || r < 0) return 0;
        return nCr(n + 1 , r + 1);
    }

} // namespace comb


int n , a , b;
set<int> Exc;
void gen(int E) {
    if (E > 10 * n) {
        return;
    }
    if (E > 0 && E <= 9 * n) Exc.insert(E);
    gen(E * 10 + a);
    gen(E * 10 + b);
}


void testcase( ) {
    cin >> a >> b >> n;
    comb::init( );
    gen(0);
    auto f = [] (int E) ->ll {
        int c = (a - b);
        int E0 = E - b * n;
        int x = E0 / c;
        if (x < 0 || x > n) return 0;
        int y = n - x;
        if (x * a + y * b != E) return 0;
        return comb::nCr(n , x);
    };
    ll ans = 0LL;
    for (auto& E : Exc) {
        ans += f(E);
        ans %= comb::MOD;
    }
    cout << ans;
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
