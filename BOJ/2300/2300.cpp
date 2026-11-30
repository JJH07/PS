//  Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> buildings(n);
    for(auto &[x, y] : buildings)
    {
        std::cin >> x >> y;
    }
    std::sort(buildings.begin(), buildings.end());

    std::vector<int> dp(n + 1, 0);
    for(int start = n - 1; start >= 0; start--)
    {
        dp[start] = INT_MAX;
        int maxHeight = 0;
        for(int end = start; end < n; end++)
        {
            maxHeight = std::max(maxHeight, std::abs(buildings[end].second));
            int width = buildings[end].first - buildings[start].first;
            dp[start] = std::min(dp[start], std::max(maxHeight * 2, width) + dp[end + 1]);
        }
    }
    std::cout << dp[0] << '\n';
    return 0;
}
