import java.io.*;
import java.util.*;
import java.math.*;

public class elderberry_mb_bigdecimal {
    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in))) {
            StringTokenizer st = new StringTokenizer(in.readLine());
            MathContext mc = new MathContext(100);
            BigDecimal v12 = new BigDecimal(12, mc);
            BigDecimal v40 = new BigDecimal(40, mc);
            BigDecimal a = new BigDecimal(st.nextToken(), mc).divide(v12, mc);
            BigDecimal b = new BigDecimal(st.nextToken(), mc).divide(v12, mc);
            BigDecimal c = new BigDecimal(st.nextToken(), mc).divide(v40, mc);
            BigDecimal max = a.max(b).max(c);
            System.out.println(max.subtract(a).multiply(v12)
                       + " " + max.subtract(b).multiply(v12)
                       + " " + max.subtract(c).multiply(v40));
        }
    }
}
