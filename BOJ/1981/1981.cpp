#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>

int n, grid[101][101];
constexpr int dr[4] = {1, 0, -1, 0};
constexpr int dc[4] = {0, 1, 0, -1};

bool canReach(int range)
{
    const int first = std::max({0, grid[1][1] - range, grid[n][n] - range});
    const int last = std::min({200 - range, grid[1][1], grid[n][n]});
    for(int low = first; low <= last; low++)
    {
        const int high = low + range;
        bool visited[101][101]{};
        std::queue<std::pair<int, int>> q;
        visited[1][1] = true;
        q.push({1, 1});
        while(!q.empty())
        {
            auto [row, col] = q.front();
            q.pop();
            if(row == n && col == n)
            {
                return true;
            }
            for(int dir = 0; dir < 4; dir++)
            {
                int nextRow = row + dr[dir], nextCol = col + dc[dir];
                if(nextRow < 1 || nextCol < 1 || nextRow > n || nextCol > n ||
                   visited[nextRow][nextCol])
                {
                    continue;
                }
                if(grid[nextRow][nextCol] >= low && grid[nextRow][nextCol] <= high)
                {
                    visited[nextRow][nextCol] = true;
                    q.push({nextRow, nextCol});
                }
            }
        }
    }
    return false;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n;
    for(int row = 1; row <= n; row++)
    {
        for(int col = 1; col <= n; col++)
        {
            std::cin >> grid[row][col];
        }
    }
    int left = 0, right = 200;
    while(left <= right)
    {
        int mid = (left + right) / 2;
        if(canReach(mid))
        {
            right = mid - 1;
        }
        else
        {
            left = mid + 1;
        }
    }
    std::cout << left << '\n';
    return 0;
}
