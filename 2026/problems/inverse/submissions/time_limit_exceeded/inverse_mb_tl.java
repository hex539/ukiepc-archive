import java.io.*;
import java.util.*;

public class inverse_mb_tl {
    static record Answer(long a, long b) {}

    static Answer solve(int n) {
        for (long s = 4 * n + 1; ; ++s) {
            long d = s * (s - 4 * n);
            long dd0 = (long) Math.sqrt(d);
            long dd;
            if ((dd0 - 1) * (dd0 - 1) == d) {
                dd = dd0 - 1;
            } else if (dd0 * dd0 == d) {
                dd = dd0;
            } else if ((dd0 + 1) * (dd0 + 1) == d) {
                dd = dd0 + 1;
            } else continue;
            if (s > dd && (s & 1) == (dd & 1)) {
                return new Answer((s - dd) >>> 1, (s + dd) >>> 1);
            }
        }
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            int n = Integer.parseInt(in.readLine());
            Answer a = solve(n);
            System.out.println(a.a + " " + a.b);
        }
    }
}
