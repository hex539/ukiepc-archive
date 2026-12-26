import java.io.*;
import java.util.*;

public class fellwalking_mb {
    private static record Edge(int a, int b, int minH, int maxH) implements Comparable<Edge> {
        public int compareTo(Edge that) {
            return maxH - that.maxH;
        }
    }

    private static class DisjointSet {
        private final int[] p, r;

        DisjointSet(int n) {
            p = new int[n];
            r = new int[n];
        }

        void reset() {
            Arrays.fill(r, 0);
            for (int i = 0; i < p.length; ++i) {
                p[i] = i;
            }
        }

        void unite(int a, int b) {
            a = get(a);
            b = get(b);
            if (a != b) {
                if (r[a] == r[b]) {
                    ++r[a];
                }
                if (r[a] > r[b]) {
                    p[b] = a;
                } else {
                    p[a] = b;
                }
            }
        }

        int get(int a) {
            int root = a;
            while (root != p[root]) {
                root = p[root];
            }
            while (a != root) {
                int aa = p[a];
                p[a] = root;
                a = aa;
            }
            return root;
        }

        boolean isDone(int a, int b) {
            unite(a, b);
            return get(0) == get(1);
        }
    }

    public static void main(String[] args) throws IOException {
        Input in = new Input();
        int n = in.nextInt();
        int m = in.nextInt();
        int[] h = new int[n];
        for (int i = 0; i < n; ++i) {
            h[i] = in.nextInt();
        }
        Edge[] edges = new Edge[m];
        for (int i = 0; i < m; ++i) {
            int a = in.nextInt() - 1;
            int b = in.nextInt() - 1;
            edges[i] = new Edge(a, b, Math.min(h[a], h[b]), Math.max(h[a], h[b]));
        }
        Arrays.sort(edges);

        int answer = 1000001;
        DisjointSet ds = new DisjointSet(n);
        for (int base = 0; base < n; ++base) {
            int hb = h[base];
            if (hb > Math.min(h[0], h[1]) || Math.max(h[0], h[1]) - answer > hb) {
                continue;
            }
            ds.reset();
            for (Edge e : edges) {
                if (e.maxH - hb >= answer) {
                    break;
                }
                if (e.minH >= hb && ds.isDone(e.a, e.b)) {
                    answer = e.maxH - hb;
                    break;
                }
            }
        }
        System.out.println(answer);
    }

    private static class Input {
        byte[] buf = new byte[2048];
        int curr, size;

        char next() throws IOException {
            if (curr == size) {
                curr = 0;
                size = System.in.read(buf);
            }
            char rv = (char) buf[curr];
            ++curr;
            return rv;
        }

        int nextInt() throws IOException {
            char ch;
            while ((ch = next()) <= ' ');
            int rv = ch - '0';
            while ((ch = next()) > ' ') {
                rv = 10 * rv + (ch - '0');
            }
            return rv;
        }
    }
}
