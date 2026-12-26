import java.io.*;
import java.util.*;

public class Chain {
    public static void main(String[] args) {
        int n = 5000; // must be even to work
        int m = 25000;
        Random r = new Random(7234843252L);
        boolean inverted = args.length > 0 && args[0].equals("invert");

        // Generate random unique weights.
        boolean[] used = new boolean[1000001];
        int[] heights = new int[n];
        for (int i = 0; i < n; ++i) {
            int h;
            do {
                h = r.nextInt(1000001);
            } while (used[h]);
            used[h] = true;
            heights[i] = h;
        }
        Arrays.sort(heights);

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

        // Print header and heights
        System.out.println(n + " " + m);
        for (int i = 0; i < n; ++i) {
            System.out.print(inverted ? (1000000 - heights[invp[i]]) : heights[invp[i]]);
            if (i + 1 == n) {
                System.out.println();
            } else {
                System.out.print(" ");
            }
        }

        // Print the chain
        for (int i = 1; i < n / 2; ++i) {
            System.out.println((perm[2 * i - 2] + 1) + " " + (perm[2 * i] + 1));
            System.out.println((perm[2 * i - 1] + 1) + " " + (perm[2 * i + 1] + 1));
        }
        // Close the chain on the far end
        System.out.println((perm[n - 2] + 1) + " " + (perm[n - 1] + 1));
        // Print the link that would determine the answer
        System.out.println((perm[n - 2] + 1) + " " + (perm[n - 3] + 1));

        // Print more edges at the ends
        int end = 2;
        int start = 0;
        for (int t = n; t < m; t += 2) {
            System.out.println((perm[start * 2] + 1) + " " + (perm[end * 2] + 1));
            System.out.println((perm[start * 2 + 1] + 1) + " " + (perm[end * 2 + 1] + 1));
            ++start;
            if (end - start == 1) {
                start = 0;
                ++end;
            }
        }
    }
}
