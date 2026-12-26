import java.math.BigInteger;
import java.util.Scanner;

public class rgl {
    private static String rep(char c, int n) {
        StringBuilder sb = new StringBuilder(n);
        for (int i=0; i<n; i++) {
            sb.append(c);
        }
        return sb.toString();
    }

    public static void main(String[] args) {
        int[] have = new int[10];
        for (char i : new Scanner(System.in).nextLine().toCharArray()) {
            have[i - '0']++;
        }
        String res = "1" + rep('0', have[0]+1);
        for (int i=1; i<10; i++) {
            if (have[i]+1 < res.length()) {
                res = rep((char)('0'+i), have[i]+1);
            }
        }
        System.out.println(res);
    }
}
