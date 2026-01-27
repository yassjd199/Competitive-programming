/*
 * Author: yassjd199
 * https://codeforces.com/problemset/problem/219/D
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

    static int n;

    static ArrayList<int[]>[] adj = new ArrayList[N];

    static int subAns[];

    static void dfs1(int cur, int p) {

        for (int[] A : adj[cur]) {
            int nd = A[0];
            if (nd == p)
                continue;
            int cost = (A[1] == 1 ? 0 : 1);
            dfs1(nd, cur);
            subAns[cur] += cost + subAns[nd];
        }
    }

    static void dfs2(int cur, int p) {

        for (int[] A : adj[cur]) {

            int nd = A[0];
            if (nd == p)
                continue;
            int cost = (A[1] == 1 ? 0 : 1);
            int curSubAns = subAns[cur] - subAns[nd] - cost;
            subAns[nd] += curSubAns + (1 - cost);
            dfs2(nd, cur);
        }
    }

    static void testcase() {
        n = in.nextInt();
        subAns = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int i = 0; i < n - 1; i++) {
            int a = in.nextInt(), b = in.nextInt();
            adj[a].add(new int[] { b, 1 });
            adj[b].add(new int[] { a, 0 });
        }
        dfs1(1, 0);
        dfs2(1, 0);
        int mn = 1000000000;
        for (int i = 1; i <= n; i++) {
            mn = min(subAns[i], mn);
        }
        out.println(mn);
        for (int i = 1; i <= n; i++) {
            if (subAns[i] == mn) {
                out.printf("%d ", i);
            }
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