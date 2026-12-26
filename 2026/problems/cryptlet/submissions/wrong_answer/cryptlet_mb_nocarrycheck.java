import java.io.*;
import java.util.*;

public class cryptlet_mb_nocarrycheck {
    static boolean find(String a, String b, String c, int[] assg, boolean[] used, int depth) {
        if (depth == assg.length) {
            int carry = 0;
            for (int i = a.length() - 1; i >= 0; --i) {
                int va = assg[a.charAt(i) - 'a'];
                int vb = assg[b.charAt(i) - 'a'];
                int vc = assg[c.charAt(i) - 'a'];
                int sum = va + vb + carry;
                if (sum % 10 != vc) {
                    return false;
                }
                carry = sum / 10;
            }
            return true;
        } else {
            for (int i = 0; i <= 9; ++i) {
                if (!used[i]) {
                    used[i] = true;
                    assg[depth] = i;
                    if (find(a, b, c, assg, used, depth + 1)) return true;
                    used[i] = false;
                }
            }
            return false;
        }
    }

    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            StringTokenizer st = new StringTokenizer(in.readLine(), " +=");
            String a = st.nextToken();
            String b = st.nextToken();
            String c = st.nextToken();
            int n = a.length();
            int[] assg = new int[5];
            if (find(a, b, c, assg, new boolean[10], 0)) {
                for (int v : assg) {
                    System.out.print(v);
                }
                System.out.println();
            } else {
                System.out.println("impossible");
            }
        }
    }
}
