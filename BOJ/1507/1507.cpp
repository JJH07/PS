// Copyright © 2020 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, dist[21][21], totalWeight = 0;

    std::cin >> n;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            std::cin >> dist[i][j];
        }
    }
    for(int i = 1; i <= n; i++)
    {
        for(int j = i + 1; j <= n; j++)
        {
            bool needed = true;
            for(int k = 1; k <= n; k++)
            {
                if(k == i || k == j)
                {
                    continue;
                }
                int via = dist[i][k] + dist[k][j];
                if(via < dist[i][j])
                {
                    std::cout << "-1\n";
                    return 0;
                }
                if(via == dist[i][j])
                {
                    needed = false;
                }
            }
            if(needed)
            {
                totalWeight += dist[i][j];
            }
        }
    }
    std::cout << totalWeight << '\n';
    return 0;
}
