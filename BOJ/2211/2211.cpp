//  Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

struct State{
    int from, to, cost;
};

bool operator<(const State &a, const State &b)
{
    return std::tie(a.cost, a.from, a.to) > std::tie(b.cost, b.from, b.to);
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
    std::vector<std::pair<int, int>> edges;
    std::vector<int> dist(n + 1, (n + 1) * 10);
    std::priority_queue<State> pq;
    for(int i = 0; i < m; i++)
    {
        int from, to, cost;
        std::cin >> from >> to >> cost;
        adj[from].push_back({to, cost});
        adj[to].push_back({from, cost});
    }

    dist[1] = 0;
    pq.push({0, 1, 0});
    while(!pq.empty())
    {
        auto [from, to, cost] = pq.top();
        pq.pop();
        if(dist[to] < cost)
        {
            continue;
        }
        if(from > 0)
        {
            edges.push_back({from, to});
        }
        for(auto [next, weight] : adj[to])
        {
            int nextCost = cost + weight;
            if(dist[next] > nextCost)
            {
                dist[next] = nextCost;
                pq.push({to, next, nextCost});
            }
        }
    }
    std::cout << edges.size() << '\n';
    for(auto [from, to] : edges)
    {
        std::cout << from << ' ' << to << '\n';
    }
    return 0;
}
