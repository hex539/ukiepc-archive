#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <numeric>

using namespace std;

// Enumeration of different graph topology test strategies
enum GenerationMode {
    RANDOM,          // Completely uniform random transitions
    LOCALLY_DENSE,   // Highly clustered local transitions (e.g., jump to neighbors)
    STAR,            // Heavy transitions centered on one hub node
    CYCLE            // Cycle topology: 0 -> 1 -> 2 -> ... -> k-1 -> 0
};

// Generates a random lower-case string of given length
string generate_random_string(int length, mt19937& rng) {
    static const char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
    uniform_int_distribution<int> dist(0, 25);
    string s = "";
    for (int i = 0; i < length; ++i) {
        s += alphabet[dist(rng)];
    }
    return s;
}

// Generates a pool of k unique lower-case strings
vector<string> generate_name_pool(int k, mt19937& rng) {
    vector<string> pool;
    // Generate strings of length 4 to 8 to avoid collisions
    uniform_int_distribution<int> len_dist(4, 8);
    
    while ((int)pool.size() < k) {
        string cand = generate_random_string(len_dist(rng), rng);
        if (find(pool.begin(), pool.end(), cand) == pool.end()) {
            pool.push_back(cand);
        }
    }
    return pool;
}

void generate_test_case(int k, int n, GenerationMode mode, unsigned int seed) {
    mt19937 rng(seed);
    vector<string> pool = generate_name_pool(k, rng);
    
    vector<string> hops;
    hops.reserve(n);

    if (mode == RANDOM) {
        uniform_int_distribution<int> node_dist(0, k - 1);
        for (int i = 0; i < n; ++i) {
            hops.push_back(pool[node_dist(rng)]);
        }
    } 
    else if (mode == LOCALLY_DENSE) {
        // High probability of jumping to immediate physical neighbors (p = 0.8)
        // Otherwise, jump to a completely random node
        uniform_real_distribution<double> p_dist(0.0, 1.0);
        uniform_int_distribution<int> neighbor_offset(-2, 2);
        uniform_int_distribution<int> node_dist(0, k - 1);
        
        int curr = node_dist(rng);
        hops.push_back(pool[curr]);
        
        for (int i = 1; i < n; ++i) {
            if (p_dist(rng) < 0.8) {
                int offset = neighbor_offset(rng);
                while (offset == 0) offset = neighbor_offset(rng); // Prevent self-loops
                curr = (curr + offset + k) % k;
            } else {
                int next_node = node_dist(rng);
                while (next_node == curr && k > 1) next_node = node_dist(rng);
                curr = next_node;
            }
            hops.push_back(pool[curr]);
        }
    } 
    else if (mode == STAR) {
        // Node 0 is the center of the star. 
        // 70% of transitions go to or from Node 0.
        uniform_real_distribution<double> p_dist(0.0, 1.0);
        uniform_int_distribution<int> outer_dist(1, k - 1);
        
        int curr = 0;
        hops.push_back(pool[curr]);
        
        for (int i = 1; i < n; ++i) {
            if (curr == 0) {
                // Jump to an outer node
                curr = outer_dist(rng);
            } else {
                // High probability of jumping back to the center (0)
                if (p_dist(rng) < 0.7) {
                    curr = 0;
                } else {
                    curr = outer_dist(rng);
                }
            }
            hops.push_back(pool[curr]);
        }
    } 
    else if (mode == CYCLE) {
        // Transitions strictly follow adjacent cyclic indices
        int curr = 0;
        hops.push_back(pool[curr]);
        uniform_int_distribution<int> dir_dist(0, 1); // Left or right direction
        
        for (int i = 1; i < n; ++i) {
            int dir = dir_dist(rng) == 0 ? -1 : 1;
            curr = (curr + dir + k) % k;
            hops.push_back(pool[curr]);
        }
    }

    // Output formatted directly to standard output
    cout << k << " " << n << "\n";
    for (int i = 0; i < n; ++i) {
        cout << hops[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
}

int main(int argc, char** argv) {
    // Default values if no command line arguments are provided
    int k = 16;
    int n = 100000;
    GenerationMode mode = LOCALLY_DENSE;
    unsigned int seed = 42;

    if (argc >= 2) k = stoi(argv[1]);
    if (argc >= 3) n = stoi(argv[2]);
    if (argc >= 4) {
        int m = stoi(argv[3]);
        if (m == 0) mode = RANDOM;
        else if (m == 1) mode = LOCALLY_DENSE;
        else if (m == 2) mode = STAR;
        else if (m == 3) mode = CYCLE;
    }
    if (argc >= 5) seed = stoul(argv[4]);

    generate_test_case(k, n, mode, seed);

    return 0;
}

