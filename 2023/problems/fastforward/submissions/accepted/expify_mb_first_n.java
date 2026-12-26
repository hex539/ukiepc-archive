import java.io.*;
import java.util.*;

public class expify_mb_first_n {
    private static int[] readLengths(int n, String line) {
        StringTokenizer st = new StringTokenizer(line);
        int[] rv = new int[n];
        for (int i = 0; i < n; ++i) {
            rv[i] = Integer.parseInt(st.nextToken());
        }
        return rv;
    }

    private static int next(long[] prefixSums, int position, int c) {
        int left = position;
        int right = prefixSums.length;
        long toFind = prefixSums[position] + c;
        while (right - left > 1) {
            int mid = (left + right) >>> 1;
            if (prefixSums[mid] < toFind) {
                left = mid;
            } else {
                right = mid;
            }
        }
        return right;
    }

    private static int[] solve(int[] d, int c) {
        int n = d.length;
        int n2 = n * 2;
        int ln = 1;
        while ((1 << ln) < n2) {
            ++ln;
        }

        long[] prefixSums = new long[n2];
        for (int i = 0; i + 1 < n2; ++i) {
            int value = i < n ? d[i] : d[i - n];
            prefixSums[i + 1] = value + prefixSums[i];
        }

        int[][] next = new int[n2][ln];
        for (int i = n2 - 1; i >= 0; --i) {
            int[] nextI = next[i];
            nextI[0] = next(prefixSums, i, c);
            for (int j = 1; j < ln; ++j) {
                int nextm = nextI[j - 1];
                nextI[j] = nextm == n2 ? n2 : next[nextm][j - 1];
            }
        }

        int[] result = new int[n];
        for (int i = 0; i < n; ++i) {
            int target = i + n;
            int curr = i;
            int answer = 0;
            for (int level = ln - 1; curr < target && level > 0; --level) {
                while (next[curr][level] < target) {
                    answer += 1 << level;
                    curr = next[curr][level];
                }
            }
            while (curr < target) {
                ++answer;
                curr = next[curr][0];
            }
            result[i] = answer - 1;
        }
        return result;
    }

    private static void write(PrintWriter out, int[] answer) {
        int n = answer.length;
        for (int i = 0; i < n; ++i) {
            out.print(answer[i]);
            if (i + 1 < n) {
                out.print(' ');
            } else {
                out.println();
            }
        }
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in));
             PrintWriter out = new PrintWriter(System.out)) {
            StringTokenizer header = new StringTokenizer(in.readLine());
            int n = Integer.parseInt(header.nextToken());
            int c = Integer.parseInt(header.nextToken());
            int[] d = readLengths(n, in.readLine());
            int[] answer = solve(d, c);
            write(out, answer);
        }
    }
}
