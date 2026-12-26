import java.io.*;
import java.util.*;

public class inverse_mb {
    static class Context {
        final int n;
        final int[] ps, ds;
        long bestA, bestB;

        Context(int n) {
            this.n = n;
            List<Integer> psb = new ArrayList<Integer>();
            List<Integer> dsb = new ArrayList<Integer>();
            int n0 = n;
            for (int p = 2; p * p <= n0; ++p) {
                if (n0 % p == 0) {
                    psb.add(p);
                    int d = 0;
                    while (n0 % p == 0) {
                        ++d;
                        n0 /= p;
                    }
                    dsb.add(d);
                }
            }
            if (n0 > 1) {
                psb.add(n0);
                dsb.add(1);
            }
            int np = psb.size();
            ps = new int[np];
            ds = new int[np];
            for (int i = 0; i < np; ++i) {
                ps[i] = psb.get(i);
                ds[i] = dsb.get(i);
            }

            solve(0, 1, 1);
        }

        private void solve(int pi, int aa, int bb) {
            if (aa < bb) {
                long left = (long) (n) * (aa + bb);
                long right = (long) (aa) * bb;
                long x = left / right;
                long newA = aa * x;
                long newB = bb * x;
                if (bestA == 0 || bestA + bestB > newA + newB) {
                    bestA = newA;
                    bestB = newB;
                }
            }
            if (pi < ps.length) {
                solve(pi + 1, aa, bb);
                for (int i = 0, mul = ps[pi]; i < ds[pi]; ++i, mul *= ps[pi]) {
                    solve(pi + 1, aa * mul, bb);
                    solve(pi + 1, aa, bb * mul);
                }
            }
        }
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            int n = Integer.parseInt(in.readLine());
            Context ctx = new Context(n);
            System.out.println(ctx.bestA + " " + ctx.bestB);
        }
    }
}
