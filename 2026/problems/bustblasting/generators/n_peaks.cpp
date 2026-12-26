#include <iostream>

void write_peak() {
    int n = 100;
    int xmin = -10000, xmax = 10000;
    std::cout << n;
    for (int i = 0; i < n; i += 4) {
        int x0 = xmin + (xmax - xmin) / (n / 2) * (i / 2);
        int x1 = xmin + (xmax - xmin) / (n / 2) * (i / 2 + 1);
        std::cout << " " << (i == 0 ? xmin : xmin + 1) << " " << x0;
        std::cout << " " << xmax << " " << x0;
        std::cout << " " << xmax << " " << x1;
        std::cout << " " << (i + 4 >= n ? xmin : xmin + 1) << " " << x1;
    }
    std::cout << std::endl;
}

int main() {
    for (int d = 0; d < 3; ++d) {
        write_peak();
    }
    return 0;
}
