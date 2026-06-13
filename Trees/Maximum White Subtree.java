/*
 * Author: yassjd199
 * https://codeforces.com/contest/1324/problem/F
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

// classic dp on trees with 2 dfs , maximize answer at root (greedy + dp ) , then reroot and propagate answer  !
public class Main {

    static final int N = 1000006;
    static final int MOD = 1000000000 + 7;
    static int[] dx = { 0, 0, -1, 1, -1, -1, 1, 1 };
    static int[] dy = { -1, 1, 0, 0, -1, 1, -1, 1 };
    static final double EPS = 1e-9;
    static FastReader in = new FastReader();
    static PrintWriter out = new PrintWriter(System.out);

    static int n, C[], dp[];
    static ArrayList<Integer> adj[];

    static void dfs1(int cur, int p) {
        dp[cur] = (C[cur] == 1 ? 1 : -1);
        for (Integer nd : adj[cur]) {
            if (nd == p)
                continue;

            dfs1(nd, cur);
            dp[cur] += max(0, dp[nd]);
        }
    }

    static void dfs2(int cur, int p) {

        for (Integer nd : adj[cur]) {
            if (nd == p)
                continue;
            int parContrib = dp[cur] - max(0, dp[nd]);
            // dbg(nd, cur, parContrib, dp[nd]);
            dp[nd] += max(0, parContrib);
            dfs2(nd, cur);
        }
    }

    static void testcase() {
        int n = in.nextInt();
        C = in.readArray(n);
        adj = new ArrayList[n];
        dp = new int[n];
        for (int i = 0; i < n; i++)
            adj[i] = new ArrayList<>();

        for (int i = 0; i < n - 1; i++) {
            int a = in.nextInt() - 1, b = in.nextInt() - 1;
            adj[a].add(b);
            adj[b].add(a);
        }
        dfs1(0, -1);
        // dbg(dp);
        dfs2(0, -1);

        for (int i = 0; i < n; i++) {
            out.printf("%d ", dp[i]);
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