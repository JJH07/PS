#include <iostream>
#include <string>
#include <queue>
#include <algorithm>
#include <vector>
const int INF = 1e6;
struct State{
    int row, col, dir;
    State(int r, int c, int d) : row(r), col(c), dir(d){}
};
int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, -1, 0, 1};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string grid[51];
    std::vector<std::pair<int, int>> doors;
    std::queue<State> q;
    int dist[50][50][4];

    for(auto &row : dist)
    {
        for(auto &cell : row)
        {
            std::fill(cell, cell + 4, INF);
        }
    }
    std::cin >> n;
    for(int i = 0; i < n; i++)
    {
        std::cin >> grid[i];
        for(int j = 0; j < n; j++)
        {
            if(grid[i][j] == '#')
            {
                doors.push_back(std::make_pair(i, j));
            }
        }
    }
    for(int i = 0; i < 4; i++)
    {
        q.push(State(doors[0].first, doors[0].second, i));
        dist[doors[0].first][doors[0].second][i] = 0;
    }
    while(!q.empty())
    {
        auto [row, col, d] = q.front();
        q.pop();
        int mirrors = dist[row][col][d];
        while(true)
        {
            row += dr[d];
            col += dc[d];
            if(row < 0 || col < 0 || row >= n || col >= n || grid[row][col] == '*')
            {
                break;
            }
            if(grid[row][col] == '#')
            {
                if(dist[row][col][d] > mirrors)
                {
                    dist[row][col][d] = mirrors;
                }
            }
            if(grid[row][col] == '!')
            {
                for(int i = -1; i <= 1; i += 2)
                {
                    int nextDir = (4 + d + i) % 4;
                    if(dist[row][col][nextDir] > mirrors + 1)
                    {
                        dist[row][col][nextDir] = mirrors + 1;
                        q.push(State(row, col, nextDir));
                    }
                }
            }
        }
    }
    int ans = INF;
    for(int i = 0; i < 4; i++)
    {
        ans = std::min(ans, dist[doors[1].first][doors[1].second][i]);
    }
    std::cout << ans << '\n';
    return 0;
}
