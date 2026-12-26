#include <iostream>
#include <queue>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, infected = 0;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adj(n + 1);
    std::vector<int> visited(n + 1, 0);
    for(int i = 0; i < m; i++)
    {
        int from, to;
        std::cin >> from >> to;
        adj[from].push_back(to);
        adj[to].push_back(from);
    }
    std::queue<int> q;
    q.push(1);
    visited[1] = 1;
    while(!q.empty())
    {
        int node = q.front();
        q.pop();
        for(int next : adj[node])
        {
            if(!visited[next])
            {
                visited[next] = 1;
                q.push(next);
                infected++;
            }
        }
    }
    std::cout << infected << '\n';
    return 0;
}
