/**
 * Author: yassjd199
 * https://codeforces.com/contest/2193/problem/F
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


void testcase() {
	int n; cin >> n;
	ll Ax , Ay; cin >> Ax >> Ay;
	ll Bx , By; cin >> Bx >> By;
	map<ll , pll> cost;
	cost[Ax] = { Ay,Ay };
	cost[Bx] = { By,By };
	vll X(n);
	for (int i = 0; i < n; i++) {
		cin >> X[i];
		cost[X[i]] = { 0,2000000000 };

	}
	for (int i = 0; i < n; i++) {
		ll y; cin >> y;
		cost[X[i]].f = max(cost[X[i]].f , y);
		cost[X[i]].s = min(cost[X[i]].s , y);
	}
	X.clear();
	n = cost.size();
	X.resize(n);
	vll mxY(n) , mnY(n);

	int i = 0;
	for (auto el : cost) {
		X[i] = el.f;
		mxY[i] = el.s.f , mnY[i++] = el.s.s;
	}
	// dbg(X);
	// dbg(mxY);
	// dbg(mnY);
	vector<vll> dp(n , vll(2));
	dp[0][0] = dp[0][1] = 0;
	for (int i = 1; i < n; i++) {
		dp[i][0] = X[i] - X[i - 1] + min(
			mxY[i] - mnY[i] + abs(mxY[i - 1] - mnY[i]) + dp[i - 1][0] ,
			mxY[i] - mnY[i] + abs(mnY[i - 1] - mnY[i]) + dp[i - 1][1]
		);
		dp[i][1] = X[i] - X[i - 1] + min(
			mxY[i] - mnY[i] + abs(mxY[i - 1] - mxY[i]) + dp[i - 1][0] ,
			mxY[i] - mnY[i] + abs(mnY[i - 1] - mxY[i]) + dp[i - 1][1]
		);

	}
	cout << min(dp[n - 1][0] , dp[n - 1][1]) << endl;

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