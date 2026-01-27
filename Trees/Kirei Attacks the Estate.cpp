// Author: yassjd199
// https://codeforces.com/contest/2114/problem/E



#include <bits/stdc++.h>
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
const int dx[4] = { 0, 0, -1, 1 } , dy[4] = { -1, 1, 0, 0 };
// const int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1}, dy[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
//const int dx[8] = { -2, -1, -2, -1, 1, 2, 2, 1 } , dy[8] = { -1, -2, 1, 2, 2, 1, -1, -2 };
const long long mod = 1e9 + 7;
const int N = 1e6 + 1 , M = 20;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
void dbg_out() {
    cerr << endl;
}
template <typename Head , typename... Tail>
void dbg_out(Head H , Tail... T) {
    cerr << ' ' << H;
    dbg_out(T...);
}
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
//__builtin_popcount()

ll gcd(ll a , ll b) {
    return b ? gcd(b , a % b) : a;
}
int n;
vii adj[N];
ll  A[N] , p1[N] , p2[N] , dpth[N] , mn1[N] , mn2[N] , P[N];

void dfs(int cur , int p , ll c) {
    p1[cur + 1] = c * A[cur] + p1[p + 1];
    P[cur + 1] = p + 1;
    p2[cur + 1] = (c == 1 ? -1LL : 1LL) * A[cur] + p2[p + 1];
    for (auto nd : adj[cur]) {
        if (nd == p) continue;
        dpth[nd] = dpth[cur] + 1;
        dfs(nd , cur , c == 1 ? -1LL : 1LL);

    }
}

void testcase() {
    cin >> n;

    for (int i = 0; i <= n; i++) {
        adj[i].clear();
        p1[i] = p2[i] = 0;
        mn1[i] = mn2[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }
    for (int i = 0 , a , b; i < n - 1; i++) {
        cin >> a >> b;
        a-- , b--;
        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }

    dfs(0 , -1 , 1LL);



    for (int i = 0; i < n; i++) {

        if (dpth[i] % 2 == 0) {
            cout << p1[i + 1] - mn1[P[i + 1]] << " ";
        }
        else {
            cout << p2[i + 1] - mn2[P[i + 1]] << " ";
        }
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
    }

    cerr << endl
        << "Run Time: " << ((double) (clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
*   (= ._.)
*   / >  \>
*/
