// Copyright © 2020 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    bool covered[100][100] = {};
    int n, area = 0;
    std::cin >> n;
    while(n--)
    {
        int x, y;
        std::cin >> x >> y;
        for(int row = x; row < x + 10; row++)
        {
            for(int col = y; col < y + 10; col++)
            {
                if(!covered[row][col])
                {
                    covered[row][col] = true;
                    area++;
                }
            }
        }
    }
    std::cout << area << '\n';
    return 0;
}
