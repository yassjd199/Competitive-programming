/**
 * Author: yassjd199
 * Problem: https://atcoder.jp/contests/abc420/tasks/abc420_d
 * Approach: Run BFS on grid position plus toggle state; entering a toggle
 *           cell flips which marked cells can be traversed.
 * Time complexity: O(h * w)
 * Space complexity: O(h * w)
 * Similar problems in this repo:
 * - No strong match found.
 */

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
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
// const int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1}, dy[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
const long long mod = 1e9 + 7;
const int N = 1e6 + 1 , M = 20;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
template<typename T> using Set = tree<T , null_type , less<T> , rb_tree_tag , tree_order_statistics_node_update>;
template<typename K , typename V> using Map = tree<K , V , less<K> , rb_tree_tag , tree_order_statistics_node_update>;

void dbg_out( ) {
	cerr << endl;
}
template <typename Head , typename... Tail>
void dbg_out(Head H , Tail... T) {
	cerr << ' ' << H;
	dbg_out(T...);
}
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)


int dis[501][501][2];

void testcase( ) {
	int h, w; cin >> h >> w;
	vector<vector<char>> G(h, std::vector<char>(w));
	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			dis[i][j][0] = dis[i][j][1] = 1e9;
		}
	}
	int Sx, Sy, Ex, Ey;
	for (int i = 0; i < h; i++) {
		for (int j = 0 ; j < w; j++) {
			cin >> G[i][j];
			if (G[i][j] == 'S') Sx = i, Sy = j;
			if (G[i][j] == 'G') Ex = i, Ey = j;
		}
	}

	queue<vii> Q;
	dis[Sx][Sy][0] = 0;
	// dis[Sx][Sy][1] = 0;
	Q.push({Sx, Sy, 0, 0});

	auto OK = [&h, &w](int i , int j)->bool{
		return i >= 0 && i < h && j >= 0 && j < w ;

	};

	while (!Q.empty()) {
		int x = Q.front()[0], y = Q.front()[1], d = Q.front()[2], s = Q.front()[3];
		Q.pop();
		for (int k = 0; k < 4; k++) {
			int i = x + dx[k], j = y + dy[k];
			if (!OK(i, j)) continue ;
			if (G[i][j] == '#') continue;

			if (s) { // invert
				if ( G[i][j] == 'o') continue ;
				// dbg(i, j, x, y, d);

				if (dis[i][j][s] > d + 1) {
					dis[i][j][s] = d + 1;

					Q.push({i, j, dis[i][j][s], (s ^ (G[i][j] == '?'))});
				}
			}


			else {

				if (G[i][j] == 'x' ) continue;
				if (dis[i][j][s] > d + 1) {
					// dbg(i, j, x, y, d);

					dis[i][j][s] = d + 1;
					Q.push({i, j, dis[i][j][s], (s ^ (G[i][j] == '?'))});
				}
			}

		}


	}
	int ans = min(dis[Ex][Ey][0], dis[Ex][Ey][1]);
	if (ans >= 1e9) ans = -1;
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
