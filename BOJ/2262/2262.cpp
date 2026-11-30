#include <algorithm>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <vector>

int dp[256][256], minRank[256][256];

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> ranks(n);
    for(int &rank : ranks)
    {
        std::cin >> rank;
    }
    for(int left = 0; left < n; left++)
    {
        minRank[left][left] = ranks[left];
        for(int right = left + 1; right < n; right++)
        {
            minRank[left][right] = std::min(minRank[left][right - 1], ranks[right]);
        }
    }
    for(int length = 2; length <= n; length++)
    {
        for(int left = 0; left + length <= n; left++)
        {
            int right = left + length - 1;
            int &best = dp[left][right];
            best = INT_MAX;
            for(int split = left; split < right; split++)
            {
                int cost = std::abs(minRank[left][split] - minRank[split + 1][right]);
                best = std::min(best, dp[left][split] + dp[split + 1][right] + cost);
            }
        }
    }
    std::cout << dp[0][n - 1] << '\n';
    return 0;
}
