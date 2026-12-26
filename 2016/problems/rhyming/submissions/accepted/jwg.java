import java.util.*;

public class jwg {
	public static void main(String[] args) {

        String endings[][] = new String[10][];
		Scanner in = new Scanner(System.in);

		String common = in.nextLine();

		Integer ending_groups = Integer.parseInt(in.nextLine());
		for (int i = 0; i < ending_groups; i++){
    		String line = in.nextLine();
    		endings[i] = line.split(" ");
		}
		
		// Throw away anything that doesn't match.
		for (int i = 0; i < ending_groups; i++) {
			boolean found = false;
			for(int j = 0; j < endings[i].length; j++) {
				if (common.endsWith(endings[i][j])) {
					found = true;
					break;
				}
			}
			if (!found) {
				endings[i] = null;
			}
		}


		Integer checks = Integer.parseInt(in.nextLine());

		for(int k = 0; k < checks; k++){
			String check_line = in.nextLine();

			boolean found = false;
			for(int i = 0; i < ending_groups; i++) {
				if (endings[i] != null) {
					for(int j = 0; j < endings[i].length; j++) {
						if (check_line.endsWith(endings[i][j])) {
							System.out.println("YES");
							found = true;
							break;	
						}
					}
					if (found) {
						break;
					}
				}
			}
			if (!found) {
				System.out.println("NO");	
			}
		}	
	}
}
