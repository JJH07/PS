// Copyright © 2019 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int songs, average;
    std::cin >> songs >> average;
    std::cout << songs * (average - 1) + 1 << '\n';
    return 0;
}
