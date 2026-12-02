#include <iostream>

constexpr int MAX = 501;
bool reach[MAX][MAX];

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int from, to;
        std::cin >> from >> to;
        reach[from][to] = true;
    }
    for(int mid = 1; mid <= n; mid++)
    {
        for(int from = 1; from <= n; from++)
        {
            if(!reach[from][mid])
            {
                continue;
            }
            for(int to = 1; to <= n; to++)
            {
                reach[from][to] = reach[from][to] || reach[mid][to];
            }
        }
    }
    int count = 0;
    for(int node = 1; node <= n; node++)
    {
        int known = 0;
        for(int other = 1; other <= n; other++)
        {
            known += reach[node][other];
            known += reach[other][node];
        }
        if(known == n - 1)
        {
            count++;
        }
    }
    std::cout << count << '\n';
    return 0;
}
