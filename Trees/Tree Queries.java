/*
 * Author: yassjd199
 * https://codeforces.com/contest/1328/problem/E
 */

import static java.lang.Math.max;
import static java.lang.Math.min;
import static java.lang.Math.abs;
import static java.lang.Math.floor;
import static java.lang.Math.pow;
import static java.lang.Math.sqrt;
import static java.lang.Math.round;

import java.io.*;
import java.util.*;

public class G {

    static final int N = 1000006;
    static final int MOD = 1000000000 + 7;
    static int[] dx = { 0, 0, -1, 1, -1, -1, 1, 1 };
    static int[] dy = { -1, 1, 0, 0, -1, 1, -1, 1 };
    static final double EPS = 1e-9;
    static FastReader in = new FastReader();
    static PrintWriter out = new PrintWriter(System.out);
    static ArrayList<Integer> adj[];
    static int tin[], tout[], par[], tm;

    static void dfs(int cur, int p) {
        tin[cur] = ++tm;
        for (Integer nd : adj[cur]) {
            if (nd == p)
                continue;
            par[nd] = cur;
            dfs(nd, cur);
        }
        tout[cur] = tm;
    }

    static boolean isAnc(int p, int ch) {
        return tin[ch] >= tin[p] && tout[ch] <= tout[p];
    }

    // if the given nodes verify what it is needed then if i take the parent of each
    // one i should have one path
    // which contains all the parents , thats mean that if i order them then each
    // one should be an ancestor of the next one
    // use the classic time in , time out trick
    static void testcase() {
        int n = in.nextInt();
        int m = in.nextInt();
        adj = new ArrayList[n];
        tm = -1;
        tin = new int[n];
        par = new int[n];
        tout = new int[n];
        for (int i = 0; i < n; i++)
            adj[i] = new ArrayList<>();
        for (int i = 0; i < n - 1; i++) {
            int a = in.nextInt() - 1, b = in.nextInt() - 1;
            adj[a].add(b);
            adj[b].add(a);
        }
        dfs(0, -1);
        outer: while (m-- > 0) {
            int k = in.nextInt();
            ArrayList<Integer> tmp = new ArrayList<>();
            for (int i = 0; i < k; i++) {
                int v = in.nextInt();
                v--;
                if (v != 0)
                    v = par[v];
                tmp.add(v);
            }
            Collections.sort(tmp, (a, b) -> tin[a] - tin[b]);
            // dbg(tmp);
            for (int i = 1; i < k; i++) {
                if (!isAnc(tmp.get(i - 1), tmp.get(i))) {
                    out.println("NO");
                    continue outer;
                }
            }
            out.println("YES");
        }

    }

    public static void main(String[] args) {
        long start = System.currentTimeMillis();
        int t = 1;
        // t = in.nextInt();
        for (int tt = 1; tt <= t; tt++) {
            testcase();
        }
        out.flush();
        out.close();
        long end = System.currentTimeMillis();
        System.err.println("\nRun Time: " + (end - start) / 1000.0 + "s");
    }

    static void dbg(Object... o) {
        System.err.println(Arrays.deepToString(o));
    }

    static class FastReader {
        BufferedReader br;
        StringTokenizer st;

        public FastReader() {
            br = new BufferedReader(new InputStreamReader(System.in));
        }

        String next() {
            while (st == null || !st.hasMoreElements()) {
                try {
                    st = new StringTokenizer(br.readLine());
                } catch (IOException e) {
                    e.printStackTrace();
                }
            }
            return st.nextToken();
        }

        int nextInt() {
            return Integer.parseInt(next());
        }

        long nextLong() {
            return Long.parseLong(next());
        }

        double nextDouble() {
            return Double.parseDouble(next());
        }

        int[] readArray(int n) {
            int[] a = new int[n];
            for (int i = 0; i < n; i++)
                a[i] = nextInt();
            return a;
        }

        String nextLine() {
            try {
                return br.readLine();
            } catch (IOException e) {
                e.printStackTrace();
            }
            return "";
        }
    }

    /*
     * /\_/\
     * (= ._.)
     * / > \>
     */
}



/* C++ solution using LCA (u is an ancestor of v if LCA(u,v) = u ) ; 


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


int n;
vii adj[N];
int p[N][M] , depth[N] , tin[N];
int t;
void dfs(int cur , int par) {
    p[cur][0] = par;
    depth[cur] = 1 + depth[par];
    tin[cur] = ++t;
    for (int i = 1; i < M; i++) {
        p[cur][i] = p[p[cur][i - 1]][i - 1];
    }
    for (auto nd : adj[cur]) {
        if (nd != par) dfs(nd , cur);
    }
}

int LCA(int a , int b) {
    if (depth[a] < depth[b]) swap(a , b);
    int k = depth[a] - depth[b];

    // go to the same level
    for (int i = M - 1; i >= 0; i--) {
        if (k & (1 << i)) a = p[a][i];
    }
    if (a == b) return a;
    for (int i = M - 1; i >= 0; i--) {
        if (p[a][i] != p[b][i]) {
            a = p[a][i];
            b = p[b][i];
        }
    }
    return p[a][0];
}


bool isAncestor(int parent , int child) {
    return LCA(parent , child) == parent;
}


void testcase() {
    cin >> n;
    int m; cin >> m;
    for (int i = 0; i < n - 1; i++) {
        int a , b; cin >> a >> b;
        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }
    dfs(1 , 0);
    while (m--) {
        int k; cin >> k;
        vii tmp;
        for (int i = 0; i < k; i++) {
            int u; cin >> u;
            if (u != 1)
                u = p[u][0];
            tmp.emplace_back(u);
        }
        sort(all(tmp) , [&](int a , int b) {
            return tin[a] < tin[b];

        });
        // dbg(tmp);

        string ans = "YES";
        for (int i = 1; i < k; i++) {
            if (!isAncestor(tmp[i - 1] , tmp[i])) {
                ans = "NO";
                break;
            }
        }
        cout << ans << endl;
    }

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
    // cin >> _;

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

*/
