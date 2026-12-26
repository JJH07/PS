// Copyright © 2020 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    bool removed[1001] = {};
    for(int prime = 2; prime <= n; prime++)
    {
        if(removed[prime])
        {
            continue;
        }
        for(int value = prime; value <= n; value += prime)
        {
            if(removed[value])
            {
                continue;
            }
            removed[value] = true;
            if(--k == 0)
            {
                std::cout << value << '\n';
                return 0;
            }
        }
    }
    return 0;
}
