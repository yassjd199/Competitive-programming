/*
 * Author: yassjd199
 * https://codeforces.com/contest/230/problem/C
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
        int n = in.nextInt(), m = in.nextInt();

        char grid[][] = new char[n][];

        long cost[][] = new long[n][m];
        for (int i = 0; i < n; i++) {
            grid[i] = in.next().toCharArray();
            for (int j = 0; j < m; j++) {
                cost[i][j] = 100000000L;
            }
            int pos = -1;
            for (int j = m - 1; j >= 0; j--) {
                if (grid[i][j] == '1') {
                    pos = j;
                    break;
                }
            }
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '1')
                    pos = j;
                if (pos == -1)
                    continue;
                cost[i][j] = min(cost[i][j], (j - pos + m) % m);
                cost[i][j] = min(cost[i][j], (pos - j + m) % m);
            }

            pos = -1;
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '1') {
                    pos = j;
                    break;
                }
            }
            for (int j = m - 1; j >= 0; j--) {
                if (grid[i][j] == '1')
                    pos = j;
                if (pos == -1)
                    continue;
                cost[i][j] = min(cost[i][j], (pos - j + m) % m);
                cost[i][j] = min(cost[i][j], (j - pos + m) % m);

            }
        }

        long ans = 100000000;
        for (int j = 0; j < m; j++) {
            long curSm = 0;
            for (int i = 0; i < n; i++) {
                curSm += cost[i][j];
            }
            ans = min(ans, curSm);
        }

        if (ans >= 100000000)
            ans = -1;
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