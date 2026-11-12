#include <iostream>

int main() {
    int N;
    std::cin >> N;

    for (int i = 0; i < N; ++i) {
        unsigned int x;
        std::cin >> x;

        int cnt = 0;

    while (x > 0) {
        cnt += x % 2;
        x /= 2;
    }

    std::cout << cnt;

    if (i + 1 < N)
    {
        std::cout << ' ';
    }
    }

    return 0;
}