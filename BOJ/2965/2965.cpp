// Copyright © 2019 진준호. All rights reserved.

#include <algorithm>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int left, mid, right;
    std::cin >> left >> mid >> right;
    std::cout << std::max(mid - left, right - mid) - 1 << '\n';
    return 0;
}
