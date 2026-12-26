// All cards tap in at random locations and never tap out

#include <iostream>
#include <random>

using namespace std;

int main(int argc, char* argv[]) {
    // Check if there are at least two arguments (including the program name).
    int n = atoi(argv[1]);
    int m = atoi(argv[2]);
    int k = m; //atoi(argv[3]);
    int seed = atoi(argv[3]);

    // Create a random number generator engine
    std::mt19937 rng(seed); // Mersenne Twister engine

    std::uniform_int_distribution<int> piers(1, n);
    std::uniform_int_distribution<int> cards(1, m);

    cout << n << " " << m << " " << k << endl;

    for (int i = 0; i < k; ++i) {
        int p = piers(rng);
        int c = i + 1;
        cout << p << " " << c << endl;
    }
   
    return 0;
}

