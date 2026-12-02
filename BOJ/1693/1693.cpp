// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <array>
#include <climits>
#include <iostream>
#include <vector>

constexpr int MAX_COLOR = 20;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> adj(n + 1);
    for(int i = 0; i < n - 1; i++)
    {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    std::vector<int> parent(n + 1), order{1};
    order.reserve(n);
    for(int i = 0; i < n; i++)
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

    std::vector<std::array<int, MAX_COLOR + 1>> dp(n + 1);
    for(auto it = order.rbegin(); it != order.rend(); it++)
    {
        int node = *it;
        for(int color = 1; color <= MAX_COLOR; color++)
        {
            dp[node][color] = color;
        }
        for(int next : adj[node])
        {
            if(next == parent[node])
            {
                continue;
            }
            int best = INT_MAX, second = INT_MAX, bestColor = 0;
            for(int color = 1; color <= MAX_COLOR; color++)
            {
                int cost = dp[next][color];
                if(cost < best)
                {
                    second = best;
                    best = cost;
                    bestColor = color;
                }
                else
                {
                    second = std::min(second, cost);
                }
            }
            for(int color = 1; color <= MAX_COLOR; color++)
            {
                dp[node][color] += color == bestColor ? second : best;
            }
        }
    }
    std::cout << *std::min_element(dp[1].begin() + 1, dp[1].end()) << '\n';
    return 0;
}
