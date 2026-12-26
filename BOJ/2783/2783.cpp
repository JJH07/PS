// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iomanip>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    double price, weight;
    int n;
    std::cin >> price >> weight >> n;
    double minPrice = price / weight;
    while(n--)
    {
        std::cin >> price >> weight;
        minPrice = std::min(minPrice, price / weight);
    }
    double total = minPrice * 1000;
    if(total >= 10000)
    {
        std::cout << std::setprecision(7);
    }
    std::cout << total << '\n';
    return 0;
}
