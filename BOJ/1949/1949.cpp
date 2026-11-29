// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> population(n + 1);
    std::vector<std::vector<int>> adj(n + 1);
    for(int node = 1; node <= n; node++)
    {
        std::cin >> population[node];
    }
    for(int i = 0; i < n - 1; i++)
    {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    std::vector<int> parent(n + 1, 0), order{1};
    order.reserve(n);
    for(std::size_t i = 0; i < order.size(); i++)
    {
        int node = order[i];
        for(int next : adj[node])
        {
            if(next != parent[node])
            {
                parent[next] = node;
                order.push_back(next);
            }
        }
    }
    std::vector<std::array<int, 2>> dp(n + 1);
    for(auto it = order.rbegin(); it != order.rend(); ++it)
    {
        int node = *it;
        dp[node][1] = population[node];
        for(int next : adj[node])
        {
            if(next == parent[node])
            {
                continue;
            }
            dp[node][0] += std::max(dp[next][0], dp[next][1]);
            dp[node][1] += dp[next][0];
        }
    }
    std::cout << std::max(dp[1][0], dp[1][1]) << '\n';
    return 0;
}
