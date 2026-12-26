#include <algorithm>
#include <iostream>
#include <vector>

constexpr int MAX = 100;
bool visited[MAX];
std::vector<int> adj[MAX][2];

int countReachable(int node, int direction)
{
    visited[node] = true;
    int count = 0;
    for(int next : adj[node][direction])
    {
        if(!visited[next])
        {
            count += 1 + countReachable(next, direction);
        }
    }
    return count;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int heavier, lighter;
        std::cin >> heavier >> lighter;
        adj[heavier][0].push_back(lighter);
        adj[lighter][1].push_back(heavier);
    }

    int count = 0;
    const int mid = (n + 1) / 2;
    for(int node = 1; node <= n; node++)
    {
        std::fill(visited, visited + MAX, false);
        if(countReachable(node, 0) >= mid)
        {
            count++;
            continue;
        }
        std::fill(visited, visited + MAX, false);
        if(countReachable(node, 1) >= mid)
        {
            count++;
        }
    }
    std::cout << count << '\n';
    return 0;
}
