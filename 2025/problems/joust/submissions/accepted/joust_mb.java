import java.io.*;
import java.util.*;

public class joust_mb {
    static void close(boolean[][] less) {
        for (int k = 0; k < 26; ++k) {
            for (int i = 0; i < 26; ++i) {
                for (int j = 0; j < 26; ++j) {
                    less[i][j] |= less[i][k] && less[k][j];
                }
            }
        }
    }

    static boolean nothingLess(boolean[][] less, int i) {
        for (int j = 0; j < 26; ++j) {
            if (less[j][i]) {
                return false;
            }
        }
        return true;
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            int n = Integer.parseInt(in.readLine());
            boolean[][] less = new boolean[26][26];
            for (int i = 0; i < n; ++i) {
                String line = in.readLine();
                if (line.charAt(2) == '<') {
                    less[line.charAt(0) - 'a'][line.charAt(4) - 'a'] = true;
                } else {
                    less[line.charAt(4) - 'a'][line.charAt(0) - 'a'] = true;
                }
            }

            close(less);

            for (int i = 0; i < 26; ++i) {
                if (less[i][i]) {
                    System.out.println("IMPOSSIBLE");
                    return;
                }
            }

            int[] queue = new int[26];
            boolean[] used = new boolean[26];
            int head = 0, tail = 0;
            for (int i = 0; i < 26; ++i) {
                if (nothingLess(less, i)) {
                    used[i] = true;
                    queue[head++] = i;
                }
            }
            while (head > tail) {
                int curr = queue[tail++];
                for (int i = 0; i < 26; ++i) {
                    less[curr][i] = false;
                }
                for (int i = 0; i < 26; ++i) {
                    if (!used[i] && nothingLess(less, i)) {
                        used[i] = true;
                        queue[head++] = i;
                    }
                }
            }

            String word = in.readLine();
            int[] counts = new int[26];
            for (int i = 0; i < word.length(); ++i) {
                ++counts[word.charAt(i) - 'a'];
            }
            for (int v : queue) {
                while (--counts[v] >= 0) {
                    System.out.print((char) (v + 'a'));
                }
            }
            System.out.println();
        }
    }
}
