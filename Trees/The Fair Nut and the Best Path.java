/*
 * Author: yassjd199
 * https://codeforces.com/contest/1083/problem/A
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

// any simple path in a tree will be either u to ancestor of u , u to lca(u,v) to v , or just u 
// so for each node x we calculate the best and second best answer in its subtree the we take the maximul best plus second best over all nodes 
// classic problem
public class Main {

    static final int N = 1000006;
    static final int MOD = 1000000000 + 7;
    static int[] dx = { 0, 0, -1, 1, -1, -1, 1, 1 };
    static int[] dy = { -1, 1, 0, 0, -1, 1, -1, 1 };
    static final double EPS = 1e-9;
    static FastReader in = new FastReader();
    static PrintWriter out = new PrintWriter(System.out);

    static int n, W[];
    static long F[], S[];

    static void dfs(int cur, int p) {
        for (int[] el : adj[cur]) {
            int nd = el[0];
            if (nd == p)
                continue;
            dfs(nd, cur);
            long c = el[1] * 1L;
            if (F[nd] - c > F[cur]) {
                S[cur] = F[cur];
                F[cur] = F[nd] - c;
            } else if (F[nd] - c > S[cur]) {
                S[cur] = F[nd] - c;
            }
        }
        F[cur] += W[cur] * 1L;

    }

    static ArrayList<int[]> adj[] = new ArrayList[N];

    static void testcase() {
        n = in.nextInt();
        W = new int[n + 1];
        F = new long[n + 1];
        S = new long[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new ArrayList<>();
            W[i] = in.nextInt();
        }
        for (int i = 0; i < n - 1; i++) {
            int a = in.nextInt(), b = in.nextInt(), c = in.nextInt();
            adj[a].add(new int[] { b, c });
            adj[b].add(new int[] { a, c });

        }
        dfs(1, 0);
        long ans = 0;
        for (int i = 1; i <= n; i++) {
            // dbg(F[i], S[i]);
            ans = max(ans, F[i] + S[i]);
        }
        out.println(ans);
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