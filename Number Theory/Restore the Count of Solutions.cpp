/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/710/problem/D
 * Approach: Use extended Euclid to count bounded integer solutions to the
 *           equation a1*x - a2*y = b2 - b1.
 * Time: O(log(max(a1, a2))) per test case
 * Space: O(log(max(a1, a2))) recursion stack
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


ll gcd(ll a , ll b , ll& x , ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1 , y1;
    ll d = gcd(b , a % b , x1 , y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

bool find_any_solution(ll a , ll b , ll c , ll& x0 , ll& y0 , ll& g) {
    g = gcd(abs(a) , abs(b) , x0 , y0);
    if (c % g) {
        return false;
    }

    x0 *= c / g;
    y0 *= c / g;
    if (a < 0) x0 = -x0;
    if (b < 0) y0 = -y0;
    return true;
}
void shift_solution(ll& x , ll& y , ll a , ll b , ll cnt) {
    x += cnt * b;
    y -= cnt * a;
}

ll find_all_solutions(ll a , ll b , ll c , ll minx , ll maxx , ll miny , ll maxy) {
    ll x , y , g;
    if (!find_any_solution(a , b , c , x , y , g)) {
        return 0;
    }
    a /= g;
    b /= g;

    ll sign_a = a > 0 ? +1 : -1;
    ll sign_b = b > 0 ? +1 : -1;

    shift_solution(x , y , a , b , (minx - x) / b);
    if (x < minx)
        shift_solution(x , y , a , b , sign_b);
    if (x > maxx)
        return 0;
    ll lx1 = x;

    shift_solution(x , y , a , b , (maxx - x) / b);
    if (x > maxx)
        shift_solution(x , y , a , b , -sign_b);
    ll rx1 = x;

    shift_solution(x , y , a , b , -(miny - y) / a);
    if (y < miny)
        shift_solution(x , y , a , b , -sign_a);
    if (y > maxy)
        return 0;
    ll lx2 = x;

    shift_solution(x , y , a , b , -(maxy - y) / a);
    if (y > maxy)
        shift_solution(x , y , a , b , sign_a);
    ll rx2 = x;

    if (lx2 > rx2)
        swap(lx2 , rx2);
    ll lx = max(lx1 , lx2);
    ll rx = min(rx1 , rx2);

    if (lx > rx)
        return 0;
    return (rx - lx) / abs(b) + 1;
}
void testcase( ) {
    ll a1 , b1 , a2 , b2 , L , R;
    cin >> a1 >> b1 >> a2 >> b2 >> L >> R;
    ll Lx = (L - b1 + a1 - 1) / a1 , Rx = (R - b1) / a1;
    ll Ly = (L - b2 + a2 - 1) / a2 , Ry = (R - b2) / a2;
    if (R - b1 < 0 || R - b2 < 0 || Lx > Rx || Ly > Ry) {
        cout << 0;
        return;
    }
    Lx = max(Lx , 0LL);
    Ly = max(Ly , 0LL);
    cout << find_all_solutions(a1 , -a2 , b2 - b1 , Lx , Rx , Ly , Ry);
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