#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using ll = long long;
ll dp[301][301];
std::vector<std::pair<int, ll>> adj[301];

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    for(auto &row : dp)
    {
        std::fill(row, row + 301, -1);
    }

    int n, m, k;
    std::cin >> n >> m >> k;
    for(int i = 0; i < k; i++)
    {
        int from, to;
        ll score;
        std::cin >> from >> to >> score;
        if(from < to)
        {
            adj[from].push_back({to, score});
        }
    }
    for(int city = 1; city < n; city++)
    {
        std::vector<ll> best(n + 1, -1);
        for(auto [next, score] : adj[city])
        {
            best[next] = std::max(best[next], score);
        }
        adj[city].clear();
        for(int next = city + 1; next <= n; next++)
        {
            if(best[next] != -1)
            {
                adj[city].push_back({next, best[next]});
            }
        }
    }

    dp[1][m - 1] = 0;
    for(int city = 1; city < n; city++)
    {
        for(int remaining = m - 1; remaining > 0; remaining--)
        {
            if(dp[city][remaining] == -1)
            {
                continue;
            }
            for(auto [next, score] : adj[city])
            {
                dp[next][remaining - 1] = std::max(dp[next][remaining - 1], dp[city][remaining] + score);
            }
        }
    }
    ll answer = 0;
    for(int remaining = 0; remaining < m; remaining++)
    {
        answer = std::max(answer, dp[n][remaining]);
    }
    std::cout << answer << '\n';
    return 0;
}
