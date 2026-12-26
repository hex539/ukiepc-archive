// Note: This code was generated via Gemini.
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

int main() {
    long double a, b, c;
    if (cin >> a >> b >> c) {
        long double k = max({a / 12.0L, b / 12.0L, c / 40.0L});
        long double a_prime = 12.0L * k - a;
        long double b_prime = 12.0L * k - b;
        long double c_prime = 40.0L * k - c;
        
        cout << fixed << setprecision(10)
             << a_prime << " " << b_prime << " " << c_prime << "\n";
    }
    return 0;
}

