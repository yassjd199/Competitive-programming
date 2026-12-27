/**
 * Author: yassjd199
 * Problem: https://www.spoj.com/problems/FACT0/
 * Approach: Use deterministic Miller-Rabin to identify primes and Pollard's
 *           Rho to split composites, then print the sorted prime powers.
 * Time complexity: Expected O(n^(1/4)) modular steps for Pollard's Rho;
 *                  O(log n) per Miller-Rabin test.
 * Space complexity: O(log n)
 * Similar problems in this repo:
 * - Number Theory/Almost All Divisors.cpp: uses prime-factor exponents to
 *   reconstruct a number from its divisors.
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



#include <bits/stdc++.h>
using namespace std;


using u128 = __uint128_t;

namespace NT {
    // 64-bit safe modular multiplication and exponentiation
    ull modmul(ull a , ull b , ull M) {
        return (ull)((u128)a * b % M);
    }

    ull modpow(ull b , ull e , ull mod) {
        ull ans = 1;
        for (; e; b = modmul(b , b , mod) , e >>= 1)
            if (e & 1) ans = modmul(ans , b , mod);
        return ans;
    }

    // Deterministic Miller-Rabin for n < 2^64 (KACTL)
    bool isPrime(ull n) {
        if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
        ull A[ ] = { 2, 325, 9375, 28178, 450775, 9780504, 1795265022 };
        ull s = __builtin_ctzll(n - 1) , d = n >> s;
        for (ull a : A) {
            ull p = modpow(a % n , d , n) , i = s;
            while (p != 1 && p != n - 1 && a % n && i--)
                p = modmul(p , p , n);
            if (p != n - 1 && i != s) return false;
        }
        return true;
    }

    // Pollard's Rho with batched GCD (KACTL)
    ull pollard(ull n) {
        auto f = [n] (ull x) { return modmul(x , x , n) + 1; };
        ull x = 0 , y = 0 , t = 30 , prd = 2 , i = 1 , q;
        while (t++ % 40 || gcd(prd , n) == 1) {
            if (x == y) x = ++i , y = f(x);
            if ((q = modmul(prd , max(x , y) - min(x , y) , n))) prd = q;
            x = f(x); y = f(f(y));
        }
        return gcd(prd , n);
    }

    // Returns sorted prime factorization as {prime, exponent} pairs
    vector<pair<ull , int>> factorize(ull n) {
        if (n <= 1) return {};
        vector<ull> raw;
        auto rec = [&] (auto& self , ull x) -> void {
            if (x == 1) return;
            if (isPrime(x)) { raw.push_back(x); return; }
            ull d = pollard(x);
            self(self , d);
            self(self , x / d);
        };
        rec(rec , n);
        sort(raw.begin( ) , raw.end( ));
        vector<pair<ull , int>> pf;
        for (ull p : raw) {
            if (pf.empty( ) || pf.back( ).first != p) pf.push_back({ p, 1 });
            else pf.back( ).second++;
        }
        return pf;
    }

    // Generates all divisors of n (up to 103,680 for n <= 10^18)
    vector<ull> get_divisors(ull n) {
        auto pf = factorize(n);
        vector<ull> divs = { 1 };
        for (auto [p , exp] : pf) {
            int sz = divs.size( );
            ull p_pow = 1;
            for (int e = 1; e <= exp; ++e) {
                p_pow *= p;
                for (int i = 0; i < sz; ++i)
                    divs.push_back(divs[i] * p_pow);
            }
        }
        return divs; // Add sort(divs.begin(), divs.end()) if sorted order is needed
    }

    // Number of divisors d(n) = prod(e_i + 1)
    ull count_divisors(ull n) {
        ull ans = 1;
        for (auto [p , exp] : factorize(n)) ans *= (exp + 1);
        return ans;
    }

    // Sum of divisors sigma(n) = prod((p^(e+1) - 1) / (p - 1))
    u128 sum_divisors(ull n) {
        u128 ans = 1;
        for (auto [p , exp] : factorize(n)) {
            u128 term = 1 , p_pow = 1;
            for (int e = 1; e <= exp; ++e) {
                p_pow *= p;
                term += p_pow;
            }
            ans *= term;
        }
        return ans;
    }

    // Euler's Totient phi(n) = n * prod(1 - 1/p)
    ull phi(ull n) {
        ull ans = n;
        for (auto [p , exp] : factorize(n)) ans -= ans / p;
        return ans;
    }

    // Mobius function mu(n): 0 if squared prime factor, (-1)^k otherwise
    int mobius(ull n) {
        auto pf = factorize(n);
        for (auto [p , exp] : pf) if (exp > 1) return 0;
        return (pf.size( ) % 2 == 0) ? 1 : -1;
    }
}


void testcase( ) {
    ull x;
    while (cin >> x && x) {

        vector<pair<ull , int>> ans = NT::factorize(x);
        for (auto& [p , x] : ans) {
            cout << p << '^' << x << " ";
        }
        cout << "\n";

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