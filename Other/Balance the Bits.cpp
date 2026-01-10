// Author: yassjd199
//https://codeforces.com/contest/1504/problem/C

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef pair<int, int> pii;
typedef pair<long long, long long> pll;
typedef vector<int> vii;
typedef vector<long long> vll;
double eps = std::numeric_limits<double>::epsilon();
#define f first
#define s second
#define pb push_back
#define endl '\n'
#define ll long long int
#define ull unsigned long long int
const int dx[4] = { 0, 0, -1, 1 }, dy[4] = { -1, 1, 0, 0 };
// const int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1}, dy[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
const int N = 1e6 + 1, M = 30, MOD = 1e9 + 7;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
template <typename T>
using Set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <typename K, typename V>
using Map = tree<K, V, less<K>, rb_tree_tag, tree_order_statistics_node_update>;

void dbg_out() { cerr << endl; }
template <typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) {
    cerr << ' ' << H;
    dbg_out(T...);
}
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

// 1 - indexed BIT
// ll fn[N];
// void inc(int x, ll val) { for (;x < N;x += x & (-x)) fn[x] += val; }
// ll query(int x) { ll res = 0ll;for (;x;x -= x & (-x)) res += fn[x];return res; }
// ll query(int l, int r) { return l == 0 ? query(r) : query(r) - query(l - 1); }


// int p[N];
// int r[N];
// int sz;

// int find(int e) { return ((p[e] == e) ? e : p[e] = find(p[e])); }
// bool merg(int a, int b) {
//     a = find(a), b = find(b);
//     if (a == b) return 0;
//     if (r[a] > r[b]) swap(a, b);
//     r[a] += r[b];
//     p[b] = a;
//     sz--;
//     return 1;
// }
// bool sameComp(int a, int b) {
//     return find(a) == find(b);
// }
ll mod_exp(ll b, ll p, ll m = MOD) {
    ll x = 1;
    while (p) {
        if (p & 1)
            x = (x * b) % m;
        b = (b * b) % m;
        p = p >> 1;
    }
    return x;
}

ll gcd(ll a, ll b) {
    return b ? a : gcd(b, a % b);
}

ll lcm(ll a, ll b) {
    return a * (b / gcd(a, b));
}

void testcase() {
    int n; cin >> n;
    string str; cin >> str;
    char ans[n];
    int l = 0, r = n - 1;
    int c = 1;
    if (str[0] == '0' || str[n - 1] == '0') {
        cout << "NO" << endl;
        return;
    }
    ans[0] = '(';
    ans[n - 1] = ')';
    for (int i = 1; i < n - 1;i++) {
        if (str[i] == '1') {
            if (c) ans[i] = '(';
            else ans[i] = ')';
            c ^= 1;
        }

    }
    c = 1;
    while (l < r) {
        if (str[l] == '1') {
            l++;
            continue;
        }
        if (str[r] == '1') {
            r--;
            continue;
        }
        if (c) {
            ans[l] = ')';
            ans[r] = '(';
        }
        else {
            ans[l] = '(';
            ans[r] = ')';
        }
        c ^= 1;
        l++, r--;

    }

    char b[n];
    for (int i = 0; i < n;i++) {
        if (str[i] == '1') b[i] = ans[i];
        else {
            if (ans[i] == '(') b[i] = ')';
            else b[i] = '(';
        }
    }
    auto F = [&n](char* a) ->bool {
        stack<int> st;
        for (int i = 0; i < n;i++) {
            if (a[i] == '(') st.push(1);
            else {
                if (st.empty()) return false;
                st.pop();
            }
        }
        return st.empty();
    };
    if (F(ans) && F(b)) {
        cout << "YES" << endl;
    }
    else {
        cout << "NO" << endl;
        return;
    }
    for (int i = 0; i < n;i++) {
        cout << ans[i];
    }
    cout << endl;
    for (int i = 0; i < n;i++) {
        cout << b[i];
    }
    cout << endl;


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
        // dbg("~~~~~~~~~~~~~");
    }

    cerr << endl
        << "Run Time: " << ((double)(clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
 *   (= ._.)
 *   / >  \>
 */
