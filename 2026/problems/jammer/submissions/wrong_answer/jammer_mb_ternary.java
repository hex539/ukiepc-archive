import java.io.*;
import java.util.*;

public class jammer_mb_ternary {
    static record Swimmer(int index, int speed) {}

    static long evaluate(long[] sums, long[] speeds, int from, int to) {
        return sums[from - 1] + speeds[from] * (to - from + 1);
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in));
             PrintWriter out = new PrintWriter(System.out)) {
            StringTokenizer header = new StringTokenizer(in.readLine());
            StringTokenizer speedLine = new StringTokenizer(in.readLine());
            int n = Integer.parseInt(header.nextToken());
            int l = Integer.parseInt(header.nextToken());
            Swimmer[] swimmers = new Swimmer[n];
            for (int i = 0; i < n; ++i) {
                swimmers[i] = new Swimmer(i, Integer.parseInt(speedLine.nextToken()));
            }
            Arrays.sort(swimmers, Comparator.comparing(s -> s.speed));
            long[] sums = new long[n];
            long[] speeds = new long[n];
            int[][] back = new int[l][n];
            for (int i = 0; i < n; ++i) {
                speeds[i] = swimmers[i].speed;
                sums[i] = speeds[0] * (i + 1);
            }
            Arrays.fill(back[0], 0);
            for (int lane = 1; lane < l; ++lane) {
                for (int i = n - 1; i >= lane; --i) {
                    int left = lane;
                    int right = i;
                    while (right - left >= 10) {
                        int midL = (left * 2 + right) / 3;
                        int midR = (left + 2 * right) / 3;
                        long vL = evaluate(sums, speeds, midL, i);
                        long vR = evaluate(sums, speeds, midR, i);
                        if (vL > vR) {
                            right = midR;
                        } else {
                            left = midL;
                        }
                    }
                    int bestI = left;
                    long bestV = evaluate(sums, speeds, left, i);
                    for (int j = left + 1; j <= right; ++j) {
                        long currV = evaluate(sums, speeds, j, i);
                        if (currV > bestV) {
                            bestI = j;
                            bestV = currV;
                        }
                    }
                    sums[i] = bestV;
                    back[lane][i] = bestI;
                }
            }
            out.println((double) (sums[n - 1]) / n);
            int theLane = l - 1;
            int theIndex = n - 1;
            int[] answer = new int[n];
            while (theIndex >= 0) {
                int nextIndex = back[theLane][theIndex];
                for (int i = nextIndex; i <= theIndex; ++i) {
                    answer[swimmers[i].index] = theLane + 1;
                }
                --theLane;
                theIndex = nextIndex - 1;
            }
            for (int i = 0; i < n; ++i) {
                out.print(answer[i]);
                if (i + 1 == n) {
                    out.println();
                } else {
                    out.print(' ');
                }
            }
        }
    }
}
