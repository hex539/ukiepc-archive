import java.lang.Math;
import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);

        final int n = in.nextInt();
        final double g = in.nextDouble();

        double[] y = new double[n];
        for (int i=0; i<n; i++) {
            y[i] = in.nextDouble();
            y[i] *= Math.cos(in.nextDouble() * Math.PI / 180.0);
        }
        for (int i=n-2; i>=0; i--) {
            y[i] += y[i+1];
        }

        for (int i=0; i<n; i++) {
            System.out.println("" + Math.sqrt(2*g*y[i]));
        }
    }
}
