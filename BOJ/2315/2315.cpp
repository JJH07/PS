#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

using ll = long long;
constexpr ll INF = 100000000000LL;
int n;
std::vector<ll> pos, prefixPower;
std::vector<std::vector<std::array<ll, 2>>> dp;

ll solve(int left, int right, int side)
{
    if(left == 1 && right == n)
    {
        return 0;
    }
    ll &result = dp[left][right][side];
    if(result != -1)
    {
        return result;
    }
    result = INF;
    int current = side == 0 ? left : right;
    ll remainingPower = prefixPower[left - 1] + prefixPower[n] - prefixPower[right];
    if(left > 1)
    {
        result = std::min(result, solve(left - 1, right, 0) + (pos[current] - pos[left - 1]) * remainingPower);
    }
    if(right < n)
    {
        result = std::min(result, solve(left, right + 1, 1) + (pos[right + 1] - pos[current]) * remainingPower);
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int start;
    std::cin >> n >> start;
    pos.resize(n + 1);
    prefixPower.resize(n + 1);
    dp.assign(n + 1, std::vector<std::array<ll, 2>>(n + 1, std::array<ll, 2>{-1, -1}));
    for(int i = 1; i <= n; i++)
    {
        int power;
        std::cin >> pos[i] >> power;
        prefixPower[i] = prefixPower[i - 1] + power;
    }
    std::cout << solve(start, start, 0) << '\n';
    return 0;
}
