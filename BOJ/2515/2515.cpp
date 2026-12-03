// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, gap;
    std::cin >> n >> gap;
    std::vector<std::pair<int, int>> art(n + 1);
    std::vector<int> dp(n + 1);
    for(int i = 1; i <= n; i++)
    {
        std::cin >> art[i].first >> art[i].second;
    }
    std::sort(art.begin(), art.end());

    int prev = 0;
    for(int i = 1; i <= n; i++)
    {
        auto [height, price] = art[i];
        while(prev + 1 < i && height - art[prev + 1].first >= gap)
        {
            prev++;
        }
        dp[i] = std::max(dp[i - 1], dp[prev] + price);
    }
    std::cout << dp[n] << '\n';
    return 0;
}
