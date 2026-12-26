import java.math.*;
import java.util.Scanner;

fun main(args: Array<String>) {
    val scan = Scanner(System.`in`)
    val s_count = scan.nextInt()

	val settings = ArrayList<Int>(s_count)

	for (i in 0 until s_count) {
		settings.add(scan.nextInt())
	}

	val tree = scan.nextInt();
	var remainder = 30000;
	var setting = 0;

	for (i in settings) {
		val r = tree % i;
		if (r < remainder) {
		    remainder = r;
		    setting = i;
		}
	}
    System.`out`.format("%d%n", setting);
}