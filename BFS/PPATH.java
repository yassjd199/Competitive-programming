/*
 * Author: yassjd199
 * Problem: https://www.spoj.com/problems/PPATH/
 * Approach: Precompute four-digit primes, then BFS between primes that differ
 *           in exactly one digit.
 * Time complexity: O(10^4 sqrt(10^4) + T * P^2 * 4), where P is the number
 *                  of four-digit primes.
 * Space complexity: O(10^5 + P)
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

    static boolean isPrime(int y) {
        for (int i = 2; i * i <= y; i++) {
            if (y % i == 0) {
                return false;
            }
        }
        return true;
    }

    static ArrayList<Integer> primes = new ArrayList<>();

    static boolean check(int x, int y) {

        int diffCnt = 0;
        while (x > 0) {
            if ((x % 10) != (y % 10)) {
                diffCnt++;
            }
            if (diffCnt > 1)
                return false;
            x /= 10;
            y /= 10;
        }
        return true;
    }

    static void testcase() {
        int a = in.nextInt(), b = in.nextInt();

        Queue<Integer> Q = new LinkedList<>();
        int dis[] = new int[100000];
        Arrays.fill(dis, 100000);

        Q.add(a);
        dis[a] = 0;
        while (!Q.isEmpty()) {
            int tp = Q.poll();
            // dbg(tp, dis[tp]);
            for (Integer prime : primes) {
                if (check(tp, prime) && dis[prime] > 1 + dis[tp]) {
                    Q.add(prime);
                    dis[prime] = dis[tp] + 1;
                }
            }
        }
        out.println(dis[b]);
    }

    public static void main(String[] args) {
        long start = System.currentTimeMillis();
        for (int i = 1001; i <= 9999; i++) {
            if (isPrime(i))
                primes.add(i);
        }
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
