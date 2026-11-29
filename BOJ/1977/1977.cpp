// Copyright © 2019 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int lower, upper;
    std::cin >> lower >> upper;
    int sum = 0, smallest = -1;
    for(int root = 1; root <= 100; root++)
    {
        int square = root * root;
        if(square > upper)
        {
            break;
        }
        if(square < lower)
        {
            continue;
        }
        if(smallest == -1)
        {
            smallest = square;
        }
        sum += square;
    }
    if(smallest == -1)
    {
        std::cout << -1 << '\n';
    }
    else
    {
        std::cout << sum << '\n' << smallest << '\n';
    }
    return 0;
}
