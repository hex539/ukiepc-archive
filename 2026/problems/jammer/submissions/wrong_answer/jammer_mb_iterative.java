import java.io.*;
import java.util.*;

public class jammer_mb_iterative {
    static record Swimmer(int index, int speed) {}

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
            long[] speeds = new long[n];
            for (int i = 0; i < n; ++i) {
                speeds[i] = swimmers[i].speed;
            }
            long bestSum = 0;
            int[] bestAnswer = null;
            Random r = new Random();
            for (int attempt = 0; attempt < 10000; ++attempt) {

            int[] laneStarts = new int[l];
            boolean[] used = new boolean[n];
            used[0] = true;
            for (int i = 1; i < l; ++i) {
                int v;
                do {
                    v = r.nextInt(n);
                } while (used[v]);
                used[v] = true;
                laneStarts[i] = v;
            }
            Arrays.sort(laneStarts);
            while (true) {
                boolean changed = false;
                for (int i = 1; i < l; ++i) {
                    int prevStart = laneStarts[i - 1];
                    int min = prevStart + 1;
                    int max = i + 1 == l ? n - 1 : laneStarts[i + 1] - 1;
                    if (min < max) {
                        int bestPos = min;
                        long bestCost = speeds[prevStart] * (min - prevStart) + speeds[min] * (max - min + 1);
                        for (int t = min + 1; t <= max; ++t) {
                            long thisCost = speeds[prevStart] * (t - prevStart) + speeds[t] * (max - t + 1);
                            if (thisCost > bestCost) {
                                bestCost = thisCost;
                                bestPos = t;
                            }
                        }
                        if (laneStarts[i] != bestPos) {
                            laneStarts[i] = bestPos;
                            changed = true;
                        }
                    }
                }
                if (!changed) break;
            }
            long sum = 0;
            int[] answer = new int[n];
            for (int i = 0; i < l; ++i) {
                int from = laneStarts[i];
                int until = i + 1 == l ? n : laneStarts[i + 1];
                for (int j = from; j < until; ++j) {
                    answer[swimmers[j].index] = i + 1;
                    sum += speeds[from];
                }
            }
            if (sum > bestSum) {
                bestSum = sum;
                bestAnswer = answer;
            }

            }

            out.println((double) (bestSum) / n);
            for (int i = 0; i < n; ++i) {
                out.print(bestAnswer[i]);
                if (i + 1 == n) {
                    out.println();
                } else {
                    out.print(' ');
                }
            }
        }
    }
}
