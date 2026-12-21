/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/665/problem/E
 *
 * Approach:
 * Store previous prefix XORs in a binary trie. For each new prefix XOR, count
 * earlier prefixes whose XOR with it is at least k, then insert the new prefix.
 *
 * Complexity: O(n * B^2) time and O(n * B) space, where B = 31 bits.
 *
 * Similar problems in this repo:
 * - BinaryTrie/Vasiliy's Multiset.cpp: binary trie with counts for XOR queries.
 *   https://codeforces.com/problemset/problem/706/D
 * - BinaryTrie/Perfect Security.cpp: binary trie used to optimize XOR pairings.
 *   https://codeforces.com/problemset/problem/923/C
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

struct node {
    int nxt[2];
    int fr[2];
    node( ) {
        nxt[0] = nxt[1] = 0;
        fr[0] = fr[1] = 0;
    }
};

struct Trie {

    vector<node> T;
    int LEN;
    Trie(int _LEN) {
        T.resize(1);
        LEN = _LEN;
    }

    void insert(int x) {
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].nxt[BIT]) {
                T[cur].nxt[BIT] = T.size( );
                T.emplace_back( );
            }
            T[cur].fr[BIT]++;
            cur = T[cur].nxt[BIT];
        }
    }

    int countWordsEqualTo(int x) {
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].nxt[BIT] || !T[cur].fr[BIT]) return 0;
            if (i == 0) return T[cur].fr[BIT];
            cur = T[cur].nxt[BIT];
        }
        return 0;
    }

    // prefixLen is the number of leading bits in the LEN + 1 bit value.
    int countWordsStartingWith(int x , int prefixLen) {
        if (prefixLen < 0 || prefixLen > LEN + 1) return 0;
        if (prefixLen == 0) return T[0].fr[0] + T[0].fr[1];
        int cur = 0 , ret = 0;
        for (int i = LEN; i > LEN - prefixLen; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].nxt[BIT] || !T[cur].fr[BIT]) return 0;
            ret = T[cur].fr[BIT];
            cur = T[cur].nxt[BIT];
        }
        return ret;
    }

    void erase(ll x) {
        if (!countWordsEqualTo(x)) return;
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            T[cur].fr[BIT]--;
            cur = T[cur].nxt[BIT];
        }
    }

    ll maxXor(ll x) {
        ll ret = 0ll;
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].fr[BIT ^ 1]) {
                cur = T[cur].nxt[BIT];
            }
            else {
                cur = T[cur].nxt[BIT ^ 1];
                ret |= (1LL << i);
            }
        }

        return ret;
    }
    ll minXor(ll x) {
        ll ret = 0ll;
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].fr[BIT]) {
                cur = T[cur].nxt[BIT ^ 1];
                ret |= (1LL << i);
            }
            else {
                cur = T[cur].nxt[BIT];
            }
        }

        return ret;
    }
};




void testcase( ) {
    int n; ll k; cin >> n >> k;
    vii p(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
    }
    Trie T(M);
    T.insert(0LL);
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        p[i] ^= p[i - 1];
        int x = 0; // pattern ; 
        for (int j = M; j >= 0; j--) {
            if ((k & (1 << j))) {
                // jth bit set in k 
                if ((p[i] & (1 << j))) {
                    // do nothing
                }
                else {
                    x |= (1 << j);
                }
            }
            else {
                if ((p[i] & (1 << j))) {
                    ans += T.countWordsStartingWith(x , M - j + 1);
                    x |= (1 << j);
                }
                else {
                    ans += T.countWordsStartingWith((x | (1 << j)) , M - j + 1);
                }
            }

        }
        ans += T.countWordsEqualTo(x);
        T.insert(p[i]);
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