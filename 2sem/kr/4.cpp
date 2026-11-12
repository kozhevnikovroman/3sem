#include <iostream>

int main() {
    int N;
    std::cin >> N;

    unsigned long long* t = new unsigned long long[N];

    unsigned long long min;

    for (int i = 0; i < N; ++i) {
        std::cin >> t[i];

        if (i == 0 || t[i] < min) min = t[i];
    }

    unsigned long long K;
    std::cin >> K;

    unsigned long long left = 0;
    unsigned long long right = min * K;

    while (left < right) {

        unsigned long long mid = (left + right) / 2;

        unsigned long long c = 0;

        for (int i = 0; i < N; ++i) {

        c += mid / t[i];

        if (c >= K) break;
        }

        if (c >= K) right = mid;
        else left = mid + 1;
    }

    std::cout << left;
}