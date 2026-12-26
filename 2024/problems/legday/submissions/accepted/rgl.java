import java.io.*;
import java.util.*;

public class rgl {
  static final int MONTH=31;
  static final int WEEK=7;

  static final String REST="😎";
  static final String LEG="🦵";
  static final String ARM="💪";

  public static void main(String[] args) throws Exception {
    final BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    final int n = Integer.parseInt(br.readLine());

    final boolean[] rest = new boolean[n];
    final boolean[] leg = new boolean[n];

    for (int i=0; i<n; i++){
      final String s = br.readLine();
      if (s.contains("rest")){
        rest[i]=true;
      }
      if (s.contains("leg")){
        leg[i]=true;
      }
    }

    for (int i=0; i<31; i++){
      if (i%WEEK==0){
        System.out.print("" + (i/WEEK+1) + " ");
      }
      System.out.print(rest[i%n]?REST:leg[i%n]?LEG:ARM);
      if (i%WEEK==WEEK-1){
        System.out.println();
      }
    }
    if (MONTH%WEEK!=WEEK){
      System.out.println();
    }
  }
}
