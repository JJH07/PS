//  Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <vector>

int weight[10001], dp[10001][2];
std::vector<int> adj[10001], selected;

void buildDp(int node, int parent)
{
    dp[node][0] = 0;
    dp[node][1] = weight[node];
    for(int next : adj[node])
    {
        if(next == parent)
        {
            continue;
        }
        buildDp(next, node);
        dp[node][0] += std::max(dp[next][0], dp[next][1]);
        dp[node][1] += dp[next][0];
    }
}

void trace(int node, int parent, bool parentSelected)
{
    bool take = !parentSelected && dp[node][0] <= dp[node][1];
    if(take)
    {
        selected.push_back(node);
    }
    for(int next : adj[node])
    {
        if(next != parent)
        {
            trace(next, node, take);
        }
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    for(int node = 1; node <= n; node++)
    {
        std::cin >> weight[node];
    }
    for(int i = 0; i < n - 1; i++)
    {
        int from, to;
        std::cin >> from >> to;
        adj[from].push_back(to);
        adj[to].push_back(from);
    }
    buildDp(1, 0);
    std::cout << std::max(dp[1][0], dp[1][1]) << '\n';
    trace(1, 0, false);
    std::sort(selected.begin(), selected.end());
    for(int node : selected)
    {
        std::cout << node << ' ';
    }
    return 0;
}
