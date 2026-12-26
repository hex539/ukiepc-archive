#include <iostream>
#include <iomanip>
using namespace std;

int main(){
	float cost;
	int lawns, ignore;

	cout.precision(20);

	ignore = scanf("%f", &cost);
	ignore = scanf("%d", &lawns);

	float sum = 0;

	for(int i = 0; i < lawns; i++) {
		float w,l;
		ignore = scanf("%f %f", &w, &l);
		sum = sum + (w * l * cost);
	}

	cout<<fixed<<sum<<"\n";
}
