import java.io.*;
import java.util.*;

public class namingwine_mb {
    public static void main(String[] args) throws IOException {
        try (BufferedReader in = new BufferedReader(new InputStreamReader(System.in));
             PrintWriter out = new PrintWriter(System.out)) {
            int n = Integer.parseInt(in.readLine());
            for (int i = 0; i < n; ++i) {
                String line = in.readLine();
                int end = line.length() - 1;
                if (line.indexOf('.') >= 0) {
                    while (line.charAt(end - 1) == '0') --end;
                    if (line.charAt(end - 1) == '.') --end;
                }
                for (int j = 0; j < end; ++j) {
                    char c = line.charAt(j);
                    c = c == '.' ? 'z' : (char) (c - '0' + 'a');
                    out.print(c);
                }
                out.println();
            }
        }
    }
}
