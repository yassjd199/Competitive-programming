/**
 * Author: yassjd199
 *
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
ll gcd(ll a , ll b) {
    return (b == 0) ? a : gcd(b , a % b);
}

// We are given all the divisors of X other than 1 and X itself 
// so now lets try to build X and count its number of divs and check if it adds up !
// Mind the overfolow here, make checks (if conditions).    


ll lcm(ll a , ll b) {
    return a * (b / gcd(a , b));
}
ll exp(ll b , ll p) {
    ll x = 1;
    while (p) {
        if (p & 1)
            x = (x * b);
        b = (b * b);
        p = p >> 1;
    }
    return x;
}

void testcase() {
    int n; cin >> n;
    vll A(n);
    vii fr(N);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
        ll X = A[i];
        for (int x = 2; x * x <= X; x++) {
            int ct = 0;
            while (X % x == 0) {
                ct++;
                X /= x;
            }
            fr[x] = max(fr[x] , ct);
        }
        if (X > 1)
            fr[X] = max(fr[X] , 1);
    }
    sort(all(A));
    ll ans = 1;
    int divs = 1;
    for (int i = 2; i < N; i++) {
        ans *= exp(i , fr[i]);
        if (ans > A.back()) {
            break;
        }
    }
    if (binary_search(all(A) , ans)) {
        ans *= A[0];
        fr[A[0]]++;
    }
    ans = 1;
    for (int i = 2; i < N; i++) {
        divs *= (fr[i] + 1);
        if (divs > n + 2) {
            cout << -1 << endl;
            return;
        }
        ans *= exp(i , fr[i]);
    }
    cout << ans << endl;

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
    cin >> _;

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