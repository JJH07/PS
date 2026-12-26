// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>

int turns(int shift)
{
    int steps = std::abs(shift) % 10;
    return (std::min(steps, 10 - steps) + 2) / 3;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string start, target;
    std::cin >> n >> start >> target;

    const int INF = 2 * n + 1;
    int dp[101][10][10];
    for(auto &layer : dp)
    {
        for(auto &row : layer)
        {
            std::fill(row, row + 10, INF);
        }
    }
    dp[0][0][0] = 0;
    for(int pos = 0; pos < n; pos++)
    {
        int diff = target[pos] - start[pos];
        int pairLimit = pos + 1 < n ? 10 : 1;
        int tripleLimit = pos + 2 < n ? 10 : 1;

        // Only the next two disks can carry shifts from earlier positions.
        for(int first = 0; first < 10; first++)
        {
            for(int second = 0; second < 10; second++)
            {
                int cost = dp[pos][first][second];
                if(cost == INF)
                {
                    continue;
                }
                for(int two = 0; two < pairLimit; two++)
                {
                    for(int three = 0; three < tripleLimit; three++)
                    {
                        // The single-disk shift is forced once the longer shifts are chosen.
                        int one = diff - first - two - three;
                        int next = (second + two + three) % 10;
                        int &best = dp[pos + 1][next][three];
                        best = std::min(best, cost + turns(one) + turns(two) + turns(three));
                    }
                }
            }
        }
    }
    std::cout << dp[n][0][0] << '\n';
    return 0;
}
