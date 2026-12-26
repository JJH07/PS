// Copyright © 2020 진준호. All rights reserved.

#include <cstdlib>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int sum = 0, best = 0;
    for(int i = 0; i < 10; i++)
    {
        int score;
        std::cin >> score;
        sum += score;
        if(std::abs(sum - 100) <= std::abs(best - 100))
        {
            best = sum;
        }
    }
    std::cout << best << '\n';
    return 0;
}
