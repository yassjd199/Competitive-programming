/*
 * Author: yassjd199
 * Problem: https://vjudge.net/problem/UVA-11231
 * Approach: Use a parity formula to count the requested color in rectangles,
 *           then apply inclusion-exclusion to count valid 8-by-8 placements.
 * Time complexity: O(1) per input case
 * Space complexity: O(1)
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
    static long n, m, c;

    static long cntWhite(long i, long j) {
        long color = ((i + j) % 2 == (n + m) % 2 ? c : 1 - c);
        long ret = (i * j + 1) / 2;
        if (color == 0)
            ret = (i * j) - ret;
        return ret;
    }

    static void testcase() {
        n = m = 1;
        while (true) {
            n = in.nextLong();
            m = in.nextLong();
            c = in.nextLong();
            if (n == 0 && m == 0)
                return;
            long ans = cntWhite(n, m) - cntWhite(7, m) - cntWhite(n, 7) + cntWhite(7, 7);
            out.println(ans);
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
