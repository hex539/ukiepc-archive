import java.math.*;
import java.util.*;

fun main(args: Array<String>) {
  val scan = Scanner(System.`in`);
  var res = 0;
  for (n in 1 .. scan.nextInt()) {
    res += 32 / Math.max(1, scan.nextInt() * 2);
  }
  System.`out`.format("%.4f%n", res / 16.0);
}
