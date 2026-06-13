/*
 * Author: yassjd199
 * https://codeforces.com/contest/1036/problem/D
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
        long A[] = new long[n];
        for (int i = 0; i < n; i++) {
            A[i] = in.nextLong();
        }
        int m = in.nextInt();
        long B[] = new long[m];
        for (int i = 0; i < m; i++) {
            B[i] = in.nextLong();
        }
        int len = 0;
        long smA = 0, smB = 0;
        int a = 0, b = 0;
        for (; a < n && b < m;) {
            while (((smA == 0) || smA != smB)) {
                if (smB < smA || smA == 0) {
                    if (b < m)
                        smB += B[b++];
                }
                if (smA < smB) {
                    if (a < n)
                        smA += A[a++];
                }

                /////////////////////////////////////////////////
                if (smA < smB && a >= n) {
                    out.print(-1);
                    return;
                }
                if (smB < smA && b >= m) {
                    out.print(-1);
                    return;
                }
                if (a >= n && b >= m && smA != smB) {
                    out.print(-1);
                    return;
                }

            }
            // dbg(smA, smB);
            len++;
            smA = smB = 0;

        }
        if (a < n || b < m) // did forget this !
            len = -1;
        out.print(len);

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