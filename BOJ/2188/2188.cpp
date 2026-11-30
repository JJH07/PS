#include <iostream>
#include <vector>

int match[201], seen[201], visitId;
std::vector<int> adj[201];

bool dfs(int cow)
{
    for(int stall : adj[cow])
    {
        if(seen[stall] == visitId)
        {
            continue;
        }
        seen[stall] = visitId;
        if(match[stall] == 0 || dfs(match[stall]))
        {
            match[stall] = cow;
            return true;
        }
    }
    return false;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    for(int cow = 1; cow <= n; cow++)
    {
        int count;
        std::cin >> count;
        for(int i = 0; i < count; i++)
        {
            int stall;
            std::cin >> stall;
            adj[cow].push_back(stall);
        }
    }
    int count = 0;
    for(int cow = 1; cow <= n; cow++)
    {
        visitId++;
        count += dfs(cow);
    }
    std::cout << count << '\n';
    return 0;
}
