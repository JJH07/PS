#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    const int INF = n + 1;
    std::vector<std::vector<int>> dist(n + 1, std::vector<int>(n + 1, INF));
    int a, b;
    while(std::cin >> a >> b && !(a == -1 && b == -1))
    {
        dist[a][b] = dist[b][a] = 1;
    }
    for(int i = 1; i <= n; i++)
    {
        dist[i][i] = 0;
    }
    for(int k = 1; k <= n; k++)
    {
        for(int i = 1; i <= n; i++)
        {
            if(dist[i][k] == INF)
            {
                continue;
            }
            for(int j = 1; j <= n; j++)
            {
                dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    int minScore = INF;
    std::vector<int> candidates;
    for(int i = 1; i <= n; i++)
    {
        int score = 0;
        for(int j = 1; j <= n; j++)
        {
            if(dist[i][j] != INF)
            {
                score = std::max(score, dist[i][j]);
            }
        }
        if(score < minScore)
        {
            minScore = score;
            candidates.clear();
        }
        if(score == minScore)
        {
            candidates.push_back(i);
        }
    }
    std::cout << minScore << ' ' << candidates.size() << '\n';
    for(int id : candidates)
    {
        std::cout << id << ' ';
    }
    return 0;
}
