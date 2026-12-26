// Copyright © 2020 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n;
    std::cin >> n;
    // Each value from 0 to n appears n + 2 times, counting doubles twice.
    std::cout << n * (n + 1) * (n + 2) / 2 << '\n';
    return 0;
}
