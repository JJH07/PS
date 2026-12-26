#include <iostream>
#include <queue>
#include <vector>

bool topoSort(const std::vector<std::vector<int>> &adj, std::vector<int> &indegree, std::vector<int> &order)
{
    const int n = static_cast<int>(adj.size()) - 1;
    std::queue<int> q;
    for(int node = 1; node <= n; node++)
    {
        if(indegree[node] == 0)
        {
            q.push(node);
        }
    }
    while(!q.empty())
    {
        int node = q.front();
        q.pop();
        order.push_back(node);
        for(int next : adj[node])
        {
            if(--indegree[next] == 0)
            {
                q.push(next);
            }
        }
    }
    return static_cast<int>(order.size()) == n;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adj(n + 1);
    std::vector<int> indegree(n + 1), order;
    order.reserve(n);
    for(int i = 0; i < m; i++)
    {
        int count;
        std::cin >> count;
        if(count == 0)
        {
            continue;
        }
        int prev;
        std::cin >> prev;
        for(int j = 1; j < count; j++)
        {
            int node;
            std::cin >> node;
            adj[prev].push_back(node);
            indegree[node]++;
            prev = node;
        }
    }
    if(topoSort(adj, indegree, order))
    {
        for(int node : order)
        {
            std::cout << node << '\n';
        }
    }
    else
    {
        std::cout << "0\n";
    }
    return 0;
}
