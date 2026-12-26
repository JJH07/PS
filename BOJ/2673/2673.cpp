#include <algorithm>
#include <iostream>

constexpr int POINTS = 100;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    int partner[POINTS + 1] = {};
    for(int i = 0; i < n; i++)
    {
        int a, b;
        std::cin >> a >> b;
        if(a > b)
        {
            std::swap(a, b);
        }
        partner[b] = a;
    }

    int dp[POINTS + 1][POINTS + 1] = {};
    for(int right = 2; right <= POINTS; right++)
    {
        int mid = partner[right];
        for(int left = 1; left < right; left++)
        {
            dp[left][right] = dp[left][right - 1];
            if(mid >= left)
            {
                int withChord = dp[left][mid - 1] + 1 + dp[mid + 1][right - 1];
                dp[left][right] = std::max(dp[left][right], withChord);
            }
        }
    }
    std::cout << dp[1][POINTS] << '\n';
    return 0;
}
