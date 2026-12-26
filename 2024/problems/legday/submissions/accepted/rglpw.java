import java.io.*;
import java.util.*;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;

public class rglpw {
  static final int MONTH=31;
  static final int WEEK=7;

  public static void main(String[] args) throws Exception {
    final String REST=new String("😎".getBytes("UTF-8"), Charset.defaultCharset().name());
    final String LEG=new String("🦵".getBytes("UTF-8"),  Charset.defaultCharset().name());
    final String ARM=new String("💪".getBytes("UTF-8"), Charset.defaultCharset().name());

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

    PrintWriter pw = new PrintWriter(System.out,true,StandardCharsets.UTF_8);
    for (int i=0; i<31; i++){
      if (i%WEEK==0){
        pw.print("" + (i/WEEK+1) + " ");
      }
      pw.print(rest[i%n]?REST:leg[i%n]?LEG:ARM);
      if (i%WEEK==WEEK-1){
        pw.println();
      }
    }
    if (MONTH%WEEK!=WEEK){
      pw.println();
    }
  }
}
