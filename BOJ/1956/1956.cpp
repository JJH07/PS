#include <iostream>
#include <algorithm>

typedef long long ll;
const ll INF = 1e9;
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    ll dist[401][401];
    std::cin >> n >> m;
    for(int node = 1; node <= n; node++)
    {
        std::fill(dist[node] + 1, dist[node] + n + 1, INF);
    }
    for(int i = 0; i < m; i++)
    {
        int a, b;
        ll c;
        std::cin >> a >> b >> c;
        dist[a][b] = c;
    }
    for(int k = 1; k <= n; k++)
    {
        for(int i = 1; i <= n; i++)
        {
            if(i == k || dist[i][k] == INF)
            {
                continue;
            }
            for(int j = 1; j <= n; j++)
            {
                if(dist[k][j] == INF)
                {
                    continue;
                }
                dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
    ll minCycle = INF;
    for(int i = 1; i <= n; i++)
    {
        minCycle = std::min(minCycle, dist[i][i]);
    }
    std::cout << (minCycle == INF ? -1 : minCycle) << '\n';
    return 0;
}
