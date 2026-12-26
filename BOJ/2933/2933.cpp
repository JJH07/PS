#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using Cell = std::pair<int, int>;
constexpr int MAX = 100;
constexpr int dr[] = {-1, 0, 1, 0};
constexpr int dc[] = {0, 1, 0, -1};

int rows, cols;
std::string cave[MAX];

void settle()
{
    bool grounded[MAX][MAX] = {};
    std::queue<Cell> q;
    for(int col = 0; col < cols; col++)
    {
        if(cave[rows - 1][col] == 'x')
        {
            grounded[rows - 1][col] = true;
            q.emplace(rows - 1, col);
        }
    }
    while(!q.empty())
    {
        auto [row, col] = q.front();
        q.pop();
        for(int d = 0; d < 4; d++)
        {
            int r = row + dr[d], c = col + dc[d];
            if(r < 0 || r >= rows || c < 0 || c >= cols)
            {
                continue;
            }
            if(cave[r][c] == 'x' && !grounded[r][c])
            {
                grounded[r][c] = true;
                q.emplace(r, c);
            }
        }
    }

    // All floating cells belong to one cluster and fall the same distance.
    std::vector<Cell> floating;
    int drop = rows;
    for(int col = 0; col < cols; col++)
    {
        int obstacle = rows;
        for(int row = rows - 1; row >= 0; row--)
        {
            if(grounded[row][col])
            {
                obstacle = row;
            }
            else if(cave[row][col] == 'x')
            {
                drop = std::min(drop, obstacle - row - 1);
                floating.emplace_back(row, col);
                cave[row][col] = '.';
            }
        }
    }
    for(auto [row, col] : floating)
    {
        cave[row + drop][col] = 'x';
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> rows >> cols;
    for(int row = 0; row < rows; row++)
    {
        std::cin >> cave[row];
    }
    int throws;
    std::cin >> throws;
    for(int turn = 0; turn < throws; turn++)
    {
        int height;
        std::cin >> height;
        auto &line = cave[rows - height];
        auto col = turn % 2 == 0 ? line.find('x') : line.rfind('x');
        if(col != std::string::npos)
        {
            line[col] = '.';
            settle();
        }
    }
    for(int row = 0; row < rows; row++)
    {
        std::cout << cave[row] << '\n';
    }
    return 0;
}
