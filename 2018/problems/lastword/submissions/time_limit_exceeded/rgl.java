import java.util.*;

public class rgl {
  public static void main(String[] args) {
    Scanner ss = new Scanner(System.in);
    String s = ss.nextLine();
    for (int reps = ss.nextInt(); reps --> 0;) {
      int a = ss.nextInt();
      int b = ss.nextInt();
      s = s.substring(a, a + b);
    }
    System.out.println(s);
  }
}
