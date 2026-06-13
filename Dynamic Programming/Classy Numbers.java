/*
* Author: yassjd199
 * https://codeforces.com/contest/1036/problem/C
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

    static int dp[][][] = new int[20][4][2];

    static int F(int i, int cnt, int limit, int sz, char X[]) {
        if (cnt > 3)
            return 0;
        if (i >= sz) {
            return cnt <= 3 ? 1 : 0;
        }
        int ret = dp[i][cnt][limit];
        if (ret != -1)
            return ret;
        ret = 0;
        int l = (limit == 1) ? X[i] - '0' : 9;
        for (int d = 0; d <= l; d++) {
            if (d == l && limit == 1)
                ret += F(i + 1, cnt + (d > 0 ? 1 : 0), 1, sz, X);
            else
                ret += F(i + 1, cnt + (d > 0 ? 1 : 0), 0, sz, X);
        }

        return dp[i][cnt][limit] = ret;
    }

    static void testcase() {
        char R[], L[];
        Long l = in.nextLong();
        l--;
        L = l.toString().toCharArray();
        Long r = in.nextLong();
        R = r.toString().toCharArray();
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 4; j++) {
                dp[i][j][1] = dp[i][j][0] = -1;
            }
        }
        int ans = F(0, 0, 1, R.length, R);
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 4; j++) {
                dp[i][j][1] = dp[i][j][0] = -1;
            }
        }
        ans -= F(0, 0, 1, L.length, L);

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