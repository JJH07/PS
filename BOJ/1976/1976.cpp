#include <iostream>
#include <vector>

std::vector<int> parent;
int findRoot(int idx)
{
    if(parent[idx] < 0)
    {
        return idx;
    }
    return parent[idx] = findRoot(parent[idx]);
}
void unite(int a, int b)
{
    a = findRoot(a);
    b = findRoot(b);
    if(a == b)
    {
        return;
    }
    if(parent[a] > parent[b])
    {
        parent[b] += parent[a];
        parent[a] = b;
    }
    else
    {
        parent[a] += parent[b];
        parent[b] = a;
    }
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    parent.assign(n + 1, -1);
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            bool connected;
            std::cin >> connected;
            if(connected)
            {
                unite(i, j);
            }
        }
    }
    int group = 0;
    bool possible = true;
    for(int i = 0; i < m; i++)
    {
        int city;
        std::cin >> city;
        if(i == 0)
        {
            group = findRoot(city);
        }
        else if(findRoot(city) != group)
        {
            possible = false;
        }
    }
    std::cout << (possible ? "YES\n" : "NO\n");
    return 0;
}
