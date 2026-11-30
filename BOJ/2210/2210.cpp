#include <bitset>
#include <iostream>

int grid[5][5];
constexpr int dr[4] = {0, 1, 0, -1};
constexpr int dc[4] = {1, 0, -1, 0};
std::bitset<1000000> seen;
int count;

void dfs(int row, int col, int length, int number)
{
    if(length == 6)
    {
        if(!seen[number])
        {
            seen[number] = true;
            count++;
        }
        return;
    }
    for(int dir = 0; dir < 4; dir++)
    {
        int nextRow = row + dr[dir];
        int nextCol = col + dc[dir];
        if(nextRow < 0 || nextCol < 0 || nextRow >= 5 || nextCol >= 5)
        {
            continue;
        }
        dfs(nextRow, nextCol, length + 1, number * 10 + grid[nextRow][nextCol]);
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    for(int row = 0; row < 5; row++)
    {
        for(int col = 0; col < 5; col++)
        {
            std::cin >> grid[row][col];
        }
    }
    for(int row = 0; row < 5; row++)
    {
        for(int col = 0; col < 5; col++)
        {
            dfs(row, col, 1, grid[row][col]);
        }
    }
    std::cout << count << '\n';
    return 0;
}
