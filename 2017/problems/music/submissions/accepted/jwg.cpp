#include <iostream>
#include <iomanip>
using namespace std;

int main(){
	double length = 0;
	int notes; cin>>notes;

	cout.precision(8);

	for(int i = 0; i < notes; ++i) {
		double n; 
		cin>>n;
		if (n == 0) {
			length += 2;
		} else {
			length += 1 / n;
		}
	}

	cout<<fixed<<length<<"\n";
}