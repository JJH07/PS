#include <iostream>
#include <queue>
#include <string>
#include <vector>

struct State
{
    int row, col, cost;
};
constexpr int dr[] = {0, 1, 0, -1};
constexpr int dc[] = {1, 0, -1, 0};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::string> maze(n);
    for(auto &row : maze)
    {
        std::cin >> row;
    }
    std::vector<std::vector<int>> dist(n, std::vector<int>(n, n * n));
    std::queue<State> q;
    q.push({0, 0, 0});
    dist[0][0] = 0;
    while(!q.empty())
    {
        auto [row, col, cost] = q.front();
        q.pop();
        if(cost > dist[row][col])
        {
            continue;
        }
        for(int d = 0; d < 4; d++)
        {
            int r = row + dr[d], c = col + dc[d];
            if(r < 0 || r >= n || c < 0 || c >= n)
            {
                continue;
            }
            int nextCost = cost + (maze[r][c] == '0');
            if(nextCost < dist[r][c])
            {
                dist[r][c] = nextCost;
                q.push({r, c, nextCost});
            }
        }
    }
    std::cout << dist[n - 1][n - 1] << '\n';
    return 0;
}
