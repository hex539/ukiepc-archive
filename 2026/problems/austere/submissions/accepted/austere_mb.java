import java.io.*;
import java.util.*;

public class austere_mb {
    static class CharDesc {
        final int ch;
        int count;
        boolean isOk;
        CharDesc(int ch) {
            this.ch = ch;
        }
    }
    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            String header = in.readLine();
            int k = Integer.parseInt(header.substring(header.indexOf(' ') + 1));
            char[] sequence = in.readLine().toCharArray();
            CharDesc[] counts = new CharDesc[26];
            for (int i = 0; i < 26; ++i) {
                counts[i] = new CharDesc(i);
            }
            for (char c : sequence) {
                if (c > ' ') ++counts[c - 'a'].count;
            }
            Arrays.sort(counts, Comparator.comparing(c -> c.count));
            char replacement = (char) (counts[25].ch + 'a');
            for (int i = 0; i < k; ++i) {
                counts[25 - i].isOk = true;
            }
            Arrays.sort(counts, Comparator.comparing(c -> c.ch));
            for (int i = 0; i < sequence.length; ++i) {
                if (sequence[i] > ' ' && !counts[sequence[i] - 'a'].isOk) {
                    sequence[i] = replacement;
                }
            }
            System.out.println(sequence);
        }
    }
}
