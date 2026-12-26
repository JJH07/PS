#include <iostream>
#include <queue>
#include <utility>

using Cell = std::pair<int, int>;
constexpr int MAX = 101;
constexpr int dr[] = {1, 0, -1, 0};
constexpr int dc[] = {0, 1, 0, -1};
int rows, cols, grid[MAX][MAX];
bool visited[MAX][MAX];

void spreadAir(std::queue<Cell> &air, std::queue<Cell> &melting)
{
    while(!air.empty())
    {
        auto [row, col] = air.front();
        air.pop();
        for(int d = 0; d < 4; d++)
        {
            int r = row + dr[d], c = col + dc[d];
            if(r < 0 || r > rows || c < 0 || c > cols || visited[r][c])
            {
                continue;
            }
            visited[r][c] = true;
            if(grid[r][c] == 0)
            {
                air.emplace(r, c);
            }
            else
            {
                melting.emplace(r, c);
            }
        }
    }
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> rows >> cols;
    for(int row = 1; row <= rows; row++)
    {
        for(int col = 1; col <= cols; col++)
        {
            std::cin >> grid[row][col];
        }
    }
    std::queue<Cell> air, melting;
    air.emplace(0, 0);
    visited[0][0] = true;
    int hours = 0, lastCount = 0;
    while(true)
    {
        spreadAir(air, melting);
        if(melting.empty())
        {
            break;
        }
        lastCount = static_cast<int>(melting.size());
        air.swap(melting);
        hours++;
    }
    std::cout << hours << '\n' << lastCount << '\n';
    return 0;
}
