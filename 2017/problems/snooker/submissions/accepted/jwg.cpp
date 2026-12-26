#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main(){

string buffer;
	int n;
	getline(cin, buffer);
    n = std::stoi(buffer);

	int sum = 0, max_colour = 0, reds = 0;

	vector<string> balls = {"", "red", "yellow", "green", "brown", "blue", "pink", "black"};

	for (int i = 0; i < n; ++i) {
		string colour;
		getline(cin, colour);
		//cout<<colour<<"\n";
		for(int j=1; j < 8; ++j) {
			if (balls[j] == colour) {
				if (j == 1) {
					//cout<<"its a red\n";
					reds++;
				} else {
					//cout<<"its a color, value "<<j<<"\n";
					sum += j;
					max_colour = j > max_colour ? j : max_colour;
				}
				break;
			}
		}
	};
	if (max_colour == 0) {
		cout<<(reds >= 1)<<endl;
		return 0;
	}
	//cout<<"sum is "<<sum<<", "<<reds<<" reds @ "<<max_colour<<" each\n";
	sum = sum + (reds * (max_colour + 1));
	cout<<sum<<"\n";
};
