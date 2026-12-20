    /**
     * Created on: 2026-12-20
     * Author: yassjd199
     * Problem: https://codeforces.com/contest/652/problem/E
     *
     * Approach:
     * Find bridges with Tarjan's low-link DFS, merge non-bridge edges into
     * components, and build the component tree. DFS along the path from a to b
     * checks for an artifact on a bridge or inside a component.
     *
     * Complexity: O(n + m) time and O(n + m) space.
     *
     * Similar problems in this repo:
     * - No strong match for this bridge-component path approach was found.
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

    int n; // number of nodes
    vector<int> adj[N]; // adjacency list of graph

    vector<bool> visited;
    vector<int> tin , low;
    int timer;
    set<pii> Bridges;
    void dfs(int v , int p = -1) {
        visited[v] = true;
        tin[v] = low[v] = timer++;
        bool parent_skipped = false;
        for (int to : adj[v]) {
            if (to == p && !parent_skipped) {
                parent_skipped = true;
                continue;
            }
            if (visited[to]) {
                low[v] = min(low[v] , tin[to]);
            }
            else {
                dfs(to , v);
                low[v] = min(low[v] , low[to]);
                if (low[to] > tin[v]) {
                    Bridges.insert({ min(to , v) , max(to , v) });
                }
            }
        }
    }


    struct DSU {
        vector<int> p , r;
        vector<bool> art;
        int SetsCount;
        DSU(int n) {
            p.resize(n + 1);
            r.resize(n + 1);
            art.resize(n + 1);
            for (int i = 0; i <= n; i++) p[i] = i , r[i] = 1 , art[i] = 0;
            SetsCount = n;
        }
        int find(int e) {
            return e == p[e] ? e : p[e] = find(p[e]);
        }
        void merg(int a , int b , bool c) {
            a = find(a) , b = find(b);
            if (a == b) {
                art[a] = art[a] || c;
                return;
            }
            if (r[a] < r[b]) swap(a , b);
            SetsCount--;
            p[b] = a;
            r[a] += r[b];
            r[b] = 0ll;
            art[a] = art[a] || art[b] || c;
        }
        bool same(int a , int b) {
            return find(a) == find(b);
        }
        int rnk(int x) {
            x = find(x);
            return r[x];
        }
        int size( ) {
            return SetsCount;
        }
        bool has_artifact(int x) {
            return art[find(x)];
        }
    };

    bool dfs2(int v , int p , int target , bool found , DSU& d , vector<vector<pii>>& tree) {
        found = found || d.has_artifact(v);
        if (v == target) return found;
        for (auto& [to , c] : tree[v]) {
            if (to != p && dfs2(to , v , target , found || c , d , tree)) return true;
        }
        return false;
    }


    void testcase( ) {

        int m; cin >> n >> m;

        vector <tuple<int , int , int>> Edges;
        DSU d(n);
        for (int i = 0; i < m; i++) {
            int a , b , c; cin >> a >> b >> c;
            adj[a].emplace_back(b);
            adj[b].emplace_back(a);
            Edges.emplace_back(min(a , b) , max(a , b) , c);

        }
        timer = 0;
        visited.assign(n + 1 , false);
        tin.assign(n + 1 , -1);
        low.assign(n + 1 , -1);
        for (int i = 1; i <= n; ++i) {
            if (!visited[i])
                dfs(i);
        }

        int a , b; cin >> a >> b;


        for (auto& [a , b , c] : Edges) {
            if (Bridges.count({ a,b })) {
                continue;
            }
            d.merg(a , b , c);
        }
        vector<vector<pii>> tree(n + 1);
        for (auto& [u , v , c] : Edges) {
            if (!Bridges.count({ u , v })) continue;
            int x = d.find(u) , y = d.find(v);
            tree[x].emplace_back(y , c);
            tree[y].emplace_back(x , c);
        }

        cout << (dfs2(d.find(a) , -1 , d.find(b) , false , d , tree) ? "YES" : "NO");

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
        //cin >> _;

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