import java.io.*;
import java.util.*;

public class rgl_onefine {
  public static void main(String[] args) throws IOException {
    final BufferedReader br = new BufferedReader(new InputStreamReader(System.in));

    final String[] nmk = br.readLine().split(" ");
    final int n = Integer.parseInt(nmk[0]);
    final int m = Integer.parseInt(nmk[1]);
    final int k = Integer.parseInt(nmk[2]);

    final int[] open = new int[m];
    final int[] costs = new int[m];
    final boolean[] fine = new boolean[m];

    for (int i=0; i<k; i++) {
      final String[] pc = br.readLine().split(" ");
      final int p = Integer.parseInt(pc[0]);
      final int c = Integer.parseInt(pc[1]);
      if (open[c-1] != 0) {
        if (open[c-1] == p) {
          fine[c-1] = true;
        } else if (open[c-1] != p) {
          costs[c-1] += Math.abs(p - open[c-1]);
        }
        open[c-1] = 0;
      } else {
        open[c-1] = p;
      }
    }

    for (int i=0; i<m; i++) {
      if (open[i] != 0) {
        fine[i] = true;
      }
      if (fine[i]) {
        costs[i] += 100;
      }
    }

    for (int i : costs) {
      System.out.print(" " + i);
    }
    System.out.println();
  }
}
