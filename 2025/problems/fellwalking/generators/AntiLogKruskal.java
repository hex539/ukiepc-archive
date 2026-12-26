import java.io.*;
import java.util.*;

public class AntiLogKruskal {
    public static void main(String[] args) {
        int n = 5000;
        int m = 25000;
        Random r = new Random(723534623);
        boolean inverted = args.length > 0 && args[0].equals("invert");

        // Generate a permutation of vertices, leaving 0 and 1 untouched.
        int[] perm = new int[n];
        perm[0] = 0;
        perm[1] = 1;
        for (int i = 2; i < n; ++i) {
            int j = r.nextInt(2, i + 1);
            perm[i] = perm[j];
            perm[j] = i;
        }
        int[] invp = new int[n];
        for (int i = 0; i < n; ++i) {
            invp[perm[i]] = i;
        }

        // Heights: start & end maximum, 2 & 3 minimum, other random, unique and increasing.
        int[] h = new int[n];
        h[0] = 1000000;
        h[1] = 1000000;
        h[2] = 1;
        h[3] = 0;
        boolean[] heightUsed = new boolean[1000001];
        for (int i = 4; i < n; ++i) {
            int hh;
            do {
                hh = r.nextInt(2, 1000000);
            } while (heightUsed[hh]);
            heightUsed[hh] = true;
            h[i] = hh;
        }
        Arrays.sort(h, 4, n);

        // Output the header
        System.out.println(n + " " + m);
        for (int i = 0; i < n; ++i) {
            System.out.print(inverted ? 1000000 - h[invp[i]] : h[invp[i]]);
            if (i + 1 == n) {
                System.out.println();
            } else {
                System.out.print(" ");
            }
        }

        // Generate edges
        List<String> edges = new ArrayList<>();
        // First, add direct chains to ensure connectivity
        edges.add((perm[0] + 1) + " " + (perm[4] + 1));
        edges.add((perm[1] + 1) + " " + (perm[5] + 1));
        for (int i = 2; i + 3 < n; i += 2) {
            edges.add((perm[i] + 1) + " " + (perm[i + 2] + 1));
            edges.add((perm[i + 1] + 1) + " " + (perm[i + 3] + 1));
        }
        edges.add((perm[2] + 1) + " " + (perm[3] + 1));
        edges.add((perm[2] + 1) + " " + (perm[5] + 1)); // this will generate the answer

        // Third, generate additional edges at the top whenever possible
        int end = n / 2 - 1;
        int start = end - 2;
        while (edges.size() < m) {
            edges.add((perm[2 * start] + 1) + " " + (perm[2 * end] + 1));
            edges.add((perm[2 * start + 1] + 1) + " " + (perm[2 * end + 1] + 1));
            ++end;
            if (end == n / 2) {
                --start;
                end = start + 2;
            }
        }

        // Shuffle and print edges
        Collections.shuffle(edges, r);
        for (String e : edges) {
            System.out.println(e);
        }
    }
}
