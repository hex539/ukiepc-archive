#include <iostream>
#include <iomanip>
using namespace std;

int main(){
	double cost;
	int lawns, ignore;

	ignore = scanf("%d", &cost);
	ignore = scanf("%d", &lawns);

	double sum = 0;

	for(int i = 0; i < lawns; i++) {
		double w,l;
		ignore = scanf("%d %d", &w, &l);
		sum = sum + (w * l * cost);
	}

	cout<<fixed<<setprecision(2)<<sum<<"\n";
}