import java.util.*;

// FInds the first group that the special word matches, only matches that.

public class matchone {
	public static void main(String[] args) {

        String endings[][] = new String[10][];
		Scanner in = new Scanner(System.in);

		String common = in.nextLine();

		Integer ending_groups = Integer.parseInt(in.nextLine());
		for (int i = 0; i < ending_groups; i++){
    		String line = in.nextLine();
    		endings[i] = line.split(" ");
		}
		
		String ending_test[] = null;

		// Find a single line that matches, use only that one.
		for (int i = 0; i < ending_groups; i++) {
			for(int j = 0; j < endings[i].length; j++) {
				if (common.endsWith(endings[i][j])) {
					ending_test = endings[i];
					break;
				}
			}
			if (ending_test != null) {
				break;
			}
		}


		Integer checks = Integer.parseInt(in.nextLine());

		for(int k = 0; k < checks; k++){
			String check_line = in.nextLine();

			boolean found = false;
			for(int j = 0; j < ending_test.length; j++) {
				if (check_line.endsWith(ending_test[j])) {
					System.out.println("YES");
					found = true;
					break;	
				}
			}
			if (!found) {
				System.out.println("NO");	
			}
		}	
	}
}
