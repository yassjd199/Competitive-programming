/*
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/1084/problem/B
 * Approach: Binary search the largest level X such that every value is at
 *           least X and the total amount above X can cover the required sum.
 * Time complexity: O(n log C), where C = 10^13
 * Space complexity: O(n)
 * Similar problems in this repo:
 * - No strong match found.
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
    static long V[], S;

    static boolean ok(long X) {

        long ret = 0;
        for (int i = 0; i < n; i++) {
            if (V[i] < X)
                return false;
            ret += max(0, V[i] - X);
        }
        return ret >= S;
    }

    static void testcase() {
        n = in.nextInt();
        S = in.nextLong();
        V = new long[n];
        for (int i = 0; i < n; i++) {
            V[i] = in.nextLong();
        }

        long l = 0, r = 10000000000000L, ans = -1;

        while (l <= r) {
            long m = (r + l) / 2;
            if (ok(m)) {
                ans = m;
                l = m + 1;
            } else
                r = m - 1;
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
