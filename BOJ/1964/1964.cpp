//  Copyright © 2019 진준호. All rights reserved.

#include <iostream>

constexpr long long MOD = 45678;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n, answer;

    std::cin >> n;

    answer = (3 * n * n + 5 * n + 2) / 2 % MOD;
    std::cout << answer << '\n';
    return 0;
}
