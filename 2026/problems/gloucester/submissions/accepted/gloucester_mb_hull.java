import java.io.*;
import java.util.*;

public class gloucester_mb_hull {
    static boolean isCCW(int[] p0, int[] p1, int[] p2) {
        int dx1 = p1[0] - p0[0];
        int dy1 = p1[1] - p0[1];
        int dx2 = p2[0] - p0[0];
        int dy2 = p2[1] - p0[1];
        return dx1 * dy2 > dx2 * dy1;
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            String header = in.readLine();
            int hws = header.indexOf(' ');
            int n = Integer.parseInt(header.substring(0, hws));
            int m = Integer.parseInt(header.substring(hws + 1));

            int[][] pts = new int[n][2];
            int best = -1;
            for (int i = 0; i < n; ++i) {
                String line = in.readLine();
                int lws = line.indexOf(' ');
                pts[i][0] = Integer.parseInt(line.substring(0, lws));
                pts[i][1] = Integer.parseInt(line.substring(lws + 1));
                if (pts[i][1] == 0) {
                    if (best == -1 || pts[i][0] > pts[best][0]) {
                        best = i;
                    }
                }
            }

            int ox = pts[best][0];
            int oy = pts[best][1];

            for (int i = 0; i < n; ++i) {
                pts[i][0] -= ox;
                pts[i][1] -= oy;
            }

            Arrays.sort(pts, (l, r) -> {
                int vmul = l[0] * r[1] - l[1] * r[0];
                if (vmul != 0) return -vmul;
                return l[0] * l[0] + l[1] * l[1] - r[0] * r[0] - r[1] * r[1];
            });

            int[][] hull = new int[n][];
            hull[0] = pts[0];
            hull[1] = pts[1];
            int hullSize = 2;
            for (int i = 2; i < n; ++i) {
                int[] curr = pts[i];
                while (hullSize >= 2 && !isCCW(hull[hullSize - 2], hull[hullSize - 1], curr)) {
                    --hullSize;
                }
                hull[hullSize] = curr;
                ++hullSize;
            }
            double perimeter = 0;
            for (int i = 0; i < hullSize; ++i) {
                int j = (i + 1) % hullSize;
                int dx = hull[j][0] - hull[i][0];
                int dy = hull[j][1] - hull[i][1];
                perimeter += Math.sqrt(dx * dx + dy * dy);
            }
            double revolutions = (m - ox) / perimeter;
            System.out.println((int) Math.ceil(revolutions + 1e-9));
        }
    }
}
