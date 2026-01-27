/*
 * Author: yassjd199
 * https://codeforces.com/contest/219/problem/C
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

// dp, watch out! gotta purne the states
public class Main {

    static final int N = 1000006;
    static final int MOD = 1000000000 + 7;
    static int[] dx = { 0, 0, -1, 1, -1, -1, 1, 1 };
    static int[] dy = { -1, 1, 0, 0, -1, 1, -1, 1 };
    static final double EPS = 1e-9;
    static FastReader in = new FastReader();
    static PrintWriter out = new PrintWriter(System.out);
    static int n, k, dp[][];
    static char txt[];

    static int Solve(int i, int prev) {
        if (i >= n)
            return 0;

        int ret = dp[i][prev];
        if (ret != -1)
            return ret;

        ret = n;

        int cur = txt[i] - 'A';

        for (int d = -2; d <= 2; d++) {
            int j = cur + d;
            if (j < 0 || j >= k || j == prev)
                continue;

            int cost = (j == cur ? 0 : 1);
            ret = min(ret, cost + Solve(i + 1, j));
        }

        return dp[i][prev] = ret;
    }

    static void print(int i, int prev) {
        if (i >= n)
            return;
        int mn = n + 1;
        int ch = 0;
        int cur = txt[i] - 'A';

        for (int d = -2; d <= 2; d++) {
            int j = cur + d;
            if (j < 0 || j >= k || j == prev)
                continue;
            int cost = (j == cur ? 0 : 1);
            if (cost + Solve(i + 1, j) < mn) {
                mn = cost + Solve(i + 1, j);
                ch = j;
            }
        }
        char u = (char) (ch + 'A');
        out.print(u);
        print(i + 1, ch);

    }

    static void testcase() {
        n = in.nextInt();
        k = in.nextInt();
        dp = new int[n + 1][27];
        txt = in.next().toCharArray();
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= 26; j++)
                dp[i][j] = -1;
        }

        out.println(Solve(0, 26));
        print(0, 26);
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