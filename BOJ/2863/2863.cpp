// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <array>
#include <iostream>

int bestRotation(int a, int b, int c, int d)
{
    // All four fractions have the same positive numerator, a*d + b*c.
    std::array<int, 4> denominators = {c * d, b * d, a * b, a * c};
    auto best = std::min_element(denominators.begin(), denominators.end());
    return static_cast<int>(best - denominators.begin());
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int a, b, c, d;
    std::cin >> a >> b >> c >> d;
    std::cout << bestRotation(a, b, c, d) << '\n';
    return 0;
}
