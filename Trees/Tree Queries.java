/*
 * Author: yassjd199
 * https://codeforces.com/contest/1328/problem/E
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
    static ArrayList<Integer> adj[];
    static int tin[], tout[], par[], tm;

    static void dfs(int cur, int p) {
        tin[cur] = ++tm;
        for (Integer nd : adj[cur]) {
            if (nd == p)
                continue;
            par[nd] = cur;
            dfs(nd, cur);
        }
        tout[cur] = tm;
    }

    static boolean isAnc(int p, int ch) {
        return tin[ch] >= tin[p] && tout[ch] <= tout[p];
    }

    // if the given nodes verify what it is needed then if i take the parent of each
    // one i should have one path
    // which contains all the parents , thats mean that if i order them then each
    // one should be an ancestor of the next one
    // use the classic time in , time out trick
    static void testcase() {
        int n = in.nextInt();
        int m = in.nextInt();
        adj = new ArrayList[n];
        tm = -1;
        tin = new int[n];
        par = new int[n];
        tout = new int[n];
        for (int i = 0; i < n; i++)
            adj[i] = new ArrayList<>();
        for (int i = 0; i < n - 1; i++) {
            int a = in.nextInt() - 1, b = in.nextInt() - 1;
            adj[a].add(b);
            adj[b].add(a);
        }
        dfs(0, -1);
        outer: while (m-- > 0) {
            int k = in.nextInt();
            ArrayList<Integer> tmp = new ArrayList<>();
            for (int i = 0; i < k; i++) {
                int v = in.nextInt();
                v--;
                if (v != 0)
                    v = par[v];
                tmp.add(v);
            }
            Collections.sort(tmp, (a, b) -> tin[a] - tin[b]);
            // dbg(tmp);
            for (int i = 1; i < k; i++) {
                if (!isAnc(tmp.get(i - 1), tmp.get(i))) {
                    out.println("NO");
                    continue outer;
                }
            }
            out.println("YES");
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