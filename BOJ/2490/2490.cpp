// Copyright © 2020 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    for(int i = 0; i < 3; i++)
    {
        int zeros = 0;
        for(int j = 0; j < 4; j++)
        {
            int value;
            std::cin >> value;
            zeros += value == 0;
        }
        std::cout << "EABCD"[zeros] << '\n';
    }
    return 0;
}
