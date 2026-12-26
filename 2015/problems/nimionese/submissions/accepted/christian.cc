#include <iostream>
#include <sstream>

using namespace std;

string convertWord(string s) {
	char c = s[0];

	string teststrlow = "bcdgknpt";
	string teststrup = "BCDGKNPT";
	string teststr = teststrlow;
 
	if( isupper(c) ) {
		teststr = teststrup;
	};
	int best = 30;
	char best_char = 'b';
	for( int i = 0; i < teststr.size(); ++i ) {
		if( abs(s[0] - teststr[i]) < best ) {
			best = abs(s[0] - teststr[i]);
			best_char = teststr[i];
		}
	}
	s[0] = best_char;
	bool itson = false;
	for( int i = 0; i < s.size(); ++i ) {
		if( s[i] == '-' ) {
			itson = true;
			s.erase(i, 1);
			i--;
			continue;
		}
		if( itson ) {
			for( int j = 0; j < teststrlow.size(); ++j ) {
				if( s[i] == teststrlow[j] ) {
					s[i] = tolower(best_char);
				}
			}
		}
	}
	
	for( int i = 0; i < teststrlow.size(); ++i ) {
		char testchar = tolower( s[s.size()-1] );
		if( testchar == teststrlow[i] ) {
			int best = 30;
			string best_str = "ah";
			if( abs(testchar - 'a') < best ) {
				best = abs(testchar - 'a');
				best_str = "ah";
			}
			if( abs(testchar - 'o') < best ) {
				best = abs(testchar - 'o');
				best_str = "oh";
			}
			if( abs(testchar - 'u') < best ) {
				best = abs(testchar - 'u');
				best_str = "uh";
			}
			
			s += best_str;
			break;
		}
	}
	return s;
}

int main(void) {
	string l;
	getline( cin, l);
	stringstream s(l);
	bool first = true;
	string word;
	while( s >> word ) {
		if( first ) first = false;
		else cout << " ";
		cout << convertWord(word);
	}
	cout << endl;

	return 0;
}
