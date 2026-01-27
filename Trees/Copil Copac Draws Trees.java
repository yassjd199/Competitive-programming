/*
 * Author: yassjd199
 * https://codeforces.com/contest/1830/problem/A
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

public class Main {

    static final int N = 1000006;
    static final int MOD = 1000000000 + 7;
    static int[] dx = { 0, 0, -1, 1, -1, -1, 1, 1 };
    static int[] dy = { -1, 1, 0, 0, -1, 1, -1, 1 };
    static final double EPS = 1e-9;
    static FastReader in = new FastReader();
    static PrintWriter out = new PrintWriter(System.out);
    static int n, inp[], par[], dp[];
    static ArrayList<Integer> adj[];

    // Parent child relation chips depend on the chosen root not the input
    // obviously, so we need to now the parent of each
    // node in order to give the input time
    static void dfs1(int cur, int p) {

        for (Integer nd : adj[cur]) {
            if (nd == p)
                continue;
            par[nd] = cur;
            dfs1(nd, cur);

        }
    }

    // if some child appear before its parent then that child will be drawn after
    // one iteration counting from the draw time of its parent (very important thats
    // why we use dp)
    // the final answer will be the max over nodes draw iteration index
    static void dfs2(int cur, int p) {

        for (Integer nd : adj[cur]) {
            if (nd == p)
                continue;
            if (inp[nd] < inp[cur]) {
                dp[nd] = dp[cur] + 1;
            } else {
                dp[nd] = dp[cur];
            }
            dfs2(nd, cur);

        }
    }

    static void testcase() {
        n = in.nextInt();
        adj = new ArrayList[n + 1];
        inp = new int[n + 1];
        par = new int[n + 1];
        dp = new int[n + 1];
        for (int i = 0; i <= n; i++)
            adj[i] = new ArrayList<>();
        inp[1] = 0;
        ArrayList<int[]> Edges = new ArrayList<>();
        for (int i = 0; i < n - 1; i++) {
            int a = in.nextInt(), b = in.nextInt();
            Edges.add(new int[] { a, b });
            adj[a].add(b);
            adj[b].add(a);
        }
        // dbg(inp);
        dfs1(1, 0);

        for (int i = 0; i < n - 1; i++) {
            int a = Edges.get(i)[0];
            int b = Edges.get(i)[1];
            if (par[a] == b) {
                inp[a] = i + 1;
            } else
                inp[b] = i + 1;
        }
        int ans = 0;
        dfs2(1, 0);
        for (int i = 1; i <= n; i++) {
            ans = max(ans, dp[i]);
        }
        ans++;
        out.println(ans);
    }

    public static void main(String[] args) {
        long start = System.currentTimeMillis();
        int t = 1;
        t = in.nextInt();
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