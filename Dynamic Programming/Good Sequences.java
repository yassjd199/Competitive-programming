/*
 * Author: yassjd199
 * https://codeforces.com/contest/265/problem/D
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

    static void testcase() {

        int n = in.nextInt();
        int A[] = in.readArray(n);

        int dp[] = new int[n + 1];
        int mx[] = new int[A[n - 1] + 1];
        Arrays.fill(dp, 1);
        dp[0] = 0;
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            int Ai = A[i - 1];
            for (int j = 2; j * j <= Ai; j++) {

                if (Ai % j == 0) {
                    dp[i] = max(dp[i], 1 + mx[j]);
                }
                while (Ai % j == 0)
                    Ai /= j;
            }
            if (Ai > 1)
                dp[i] = max(dp[i], 1 + mx[Ai]);
            Ai = A[i - 1];
            for (int j = 2; j * j <= Ai; j++) {

                if (Ai % j == 0) {
                    mx[j] = max(mx[j], dp[i]);
                }
                while (Ai % j == 0)
                    Ai /= j;
            }
            if (Ai > 1)
                mx[Ai] = max(mx[Ai], dp[i]);
            ans = max(ans, dp[i]);
        }

        out.print(ans);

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
