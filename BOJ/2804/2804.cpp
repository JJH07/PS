// Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <string>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string horizontal, vertical;
    std::cin >> horizontal >> vertical;
    auto col = horizontal.find_first_of(vertical);
    auto row = vertical.find(horizontal[col]);

    std::string line(horizontal.size(), '.');
    for(std::size_t i = 0; i < vertical.size(); i++)
    {
        line[col] = vertical[i];
        std::cout << (i == row ? horizontal : line) << '\n';
    }
    return 0;
}
