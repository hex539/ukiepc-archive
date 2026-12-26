import java.util.Scanner;

public class rgl {
    public static void main(String[] args) {
        Scanner slow = new Scanner(System.in);
        double factor = slow.nextDouble();
        int n = slow.nextInt();

        double answer = 0.0;
        for (int i=0; i<n; i++) {
            double a = slow.nextDouble();
            double b = slow.nextDouble();
            answer += a*b;
        }

        System.out.format("%.7f\n", answer*factor);
    }
}
