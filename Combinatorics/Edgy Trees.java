/*
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/1139/problem/C
 * Approach: DSU groups vertices connected by zero-weight edges, then subtract
 *           the monochromatic sequences inside each component from n^k.
 * Time complexity: O(n alpha(n) + n log k)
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

public class G {

    static final int N = 1000006;
    static final int MOD = 1000000000 + 7;
    static int[] dx = { 0, 0, -1, 1, -1, -1, 1, 1 };
    static int[] dy = { -1, 1, 0, 0, -1, 1, -1, 1 };
    static final double EPS = 1e-9;
    static FastReader in = new FastReader();
    static PrintWriter out = new PrintWriter(System.out);

    static class DSU {
        private int[] p;
        private int[] rnk;
        private int Sz;

        public DSU(int var1) {
            this.p = new int[var1 + 1];
            this.rnk = new int[var1 + 1];
            this.Sz = var1;

            for (int var2 = 0; var2 <= var1; ++var2) {
                this.p[var2] = var2;
                this.rnk[var2] = 1;
            }

        }

        public int find(int var1) {
            return this.p[var1] == var1 ? var1 : (this.p[var1] = this.find(this.p[var1]));
        }

        public void merge(int var1, int var2) {
            var1 = this.find(var1);
            var2 = this.find(var2);
            if (var1 != var2) {
                if (this.rnk[var1] < this.rnk[var2]) {
                    int tmp = var1;
                    var1 = var2;
                    var2 = tmp;
                }
                this.rnk[var1] += this.rnk[var2];
                this.rnk[var2] = 0;
                this.p[var2] = var1;
                --this.Sz;
            }
        }

        public boolean same(int var1, int var2) {
            var1 = this.find(var1);
            var2 = this.find(var2);
            return var1 == var2;
        }

        public int size() {
            return this.Sz;
        }

        public int setSize(int x) {
            x = this.find(x);
            return this.rnk[x];
        }
    }

    static long exp(int aa, int p) {
        long ret = 1;
        long a = aa;
        while (p > 0) {
            if (p % 2 == 1) {
                ret = (ret * a) % MOD;
            }
            a = (a * a) % MOD;
            p >>= 1;
        }
        return ret;
    }

    static void testcase() {
        int n = in.nextInt();
        int k = in.nextInt();
        long ans = exp(n, k) - n;

        ans += MOD;
        ans %= MOD;
        // dbg(ans);
        DSU d = new DSU(n);

        for (int i = 0; i < n - 1; i++) {
            int a = in.nextInt(), b = in.nextInt();
            a--;
            b--;
            int c = in.nextInt();
            if (c == 0) {
                d.merge(a, b);
            }
        }
        boolean vis[] = new boolean[n];
        for (int i = 0; i < n; i++) {
            int par = d.find(i);
            if (!vis[par]) {
                // dbg(par, d.setSize(par));
                vis[par] = true;
                ans -= exp(d.setSize(par), k);
                ans += MOD;
                ans %= MOD;
                ans += d.setSize(par);
                ans %= MOD;
            }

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

