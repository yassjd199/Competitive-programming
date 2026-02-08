/*
 * Author: yassjd199
 * https://codeforces.com/contest/1407/problem/B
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

    static int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    static void testcase() {
        int n = in.nextInt();
        int fr[] = new int[1001];
        int MX = 0;
        for (int i = 0; i < n; i++) {
            int x = in.nextInt();
            fr[x]++;
            MX = max(MX, x);
        }
        ArrayList<Integer> ans = new ArrayList<>();
        int gc = MX;
        for (int i = gc; i > 1;) {
            int bestgc = 1;
            int best = 1;
            for (int j = 1; j * j <= i; j++) {
                if (i % j == 0) {
                    for (int mul = j; mul <= MX; mul += j) {
                        if (fr[mul] > 0) {
                            if (bestgc < gcd(gc, mul)) {

                                bestgc = gcd(gc, mul);
                                best = mul;
                            }
                        }
                    }
                    for (int mul = i / j; mul <= MX; mul += (i / j)) {
                        if (fr[mul] > 0) {
                            if (bestgc < gcd(gc, mul)) {
                                bestgc = gcd(gc, mul);
                                best = mul;
                            }
                        }
                    }
                }
            }
            gc = gcd(gc, bestgc);
            i = gc;
            if (gc == 1)
                break;
            fr[best]--;
            ans.add(best);
        }
        for (int i = 1; i <= 1000; i++) {
            while (fr[i] > 0) {
                ans.add(i);
                fr[i]--;
            }
        }
        for (Integer x : ans)
            out.printf("%d ", x);
        out.println();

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