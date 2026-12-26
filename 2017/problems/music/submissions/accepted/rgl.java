import java.math.*;
import java.util.*;

public class rgl {
  public static void main(String[] args) {
    final Scanner scan = new Scanner(System.in);
    long res = 0;
    for (int n = scan.nextInt(); n > 0; n--) {
      res += 32 / Math.max(1, 2 * scan.nextInt());
    }
    if (res % 16 == 0) {
      System.out.format("%d%n", res / 16);
    } else {
      System.out.format("%d.%04d%n", res / 16, (res % 16) * 625);
    }
  }
}
