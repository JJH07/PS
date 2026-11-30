//  Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>

constexpr int LIMIT = 100000;
constexpr int dx[5] = {0, 1, 0, -1, 0};
constexpr int dy[5] = {0, 0, 1, 0, -1};
constexpr long long INF = std::numeric_limits<long long>::max() / 4;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, prevX, prevY;
    std::cin >> n >> prevX >> prevY;
    std::array<long long, 5> prev, curr;
    prev.fill(INF);
    prev[0] = 0;
    for(int customer = 0; customer < n; customer++)
    {
        int x, y;
        std::cin >> x >> y;
        curr.fill(INF);
        for(int dir = 0; dir < 5; dir++)
        {
            int nx = x + dx[dir], ny = y + dy[dir];
            if(nx < 1 || ny < 1 || nx > LIMIT || ny > LIMIT)
            {
                continue;
            }
            for(int from = 0; from < 5; from++)
            {
                if(prev[from] == INF)
                {
                    continue;
                }
                int distance = std::abs(prevX + dx[from] - nx) + std::abs(prevY + dy[from] - ny);
                curr[dir] = std::min(curr[dir], prev[from] + distance);
            }
        }
        prev = curr;
        prevX = x;
        prevY = y;
    }
    std::cout << *std::min_element(prev.begin(), prev.end()) << '\n';
    return 0;
}
