#include <iostream>
#include <string>
#include <utility>
#include <vector>

int grid[9][9];
bool rowUsed[9][10], colUsed[9][10], boxUsed[9][10];
std::vector<std::pair<int, int>> blanks;

void readGrid()
{
    for(int row = 0; row < 9; row++)
    {
        std::string line;
        std::cin >> line;
        for(int col = 0; col < 9; col++)
        {
            int value = line[col] - '0';
            grid[row][col] = value;
            if(value == 0)
            {
                blanks.push_back({row, col});
            }
            else
            {
                rowUsed[row][value] = true;
                colUsed[col][value] = true;
                boxUsed[(row / 3) * 3 + col / 3][value] = true;
            }
        }
    }
}

bool solve(std::size_t index)
{
    if(index == blanks.size())
    {
        return true;
    }
    auto [row, col] = blanks[index];
    int box = (row / 3) * 3 + col / 3;
    for(int value = 1; value <= 9; value++)
    {
        if(rowUsed[row][value] || colUsed[col][value] || boxUsed[box][value])
        {
            continue;
        }
        rowUsed[row][value] = true;
        colUsed[col][value] = true;
        boxUsed[box][value] = true;
        if(solve(index + 1))
        {
            grid[row][col] = value;
            return true;
        }
        rowUsed[row][value] = false;
        colUsed[col][value] = false;
        boxUsed[box][value] = false;
    }
    return false;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    readGrid();
    solve(0);
    for(const auto &row : grid)
    {
        for(int value : row)
        {
            std::cout << value;
        }
        std::cout << '\n';
    }
    return 0;
}
