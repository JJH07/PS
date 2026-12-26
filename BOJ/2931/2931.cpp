#include <iostream>

constexpr int MAX = 25;
constexpr int UP = 1, RIGHT = 2, DOWN = 4, LEFT = 8;
constexpr int ALL = UP | RIGHT | DOWN | LEFT;

struct Pipe
{
    char symbol;
    int mask;
};

constexpr Pipe pipes[] = {
    {'|', UP | DOWN}, {'-', LEFT | RIGHT}, {'+', ALL},
    {'1', RIGHT | DOWN}, {'2', UP | RIGHT}, {'3', UP | LEFT}, {'4', LEFT | DOWN}
};

// The empty border lets edge cells use the same neighbor checks.
int ports[MAX + 2][MAX + 2];

int incoming(int row, int col)
{
    int mask = 0;
    if(ports[row - 1][col] & DOWN)
    {
        mask |= UP;
    }
    if(ports[row][col + 1] & LEFT)
    {
        mask |= RIGHT;
    }
    if(ports[row + 1][col] & UP)
    {
        mask |= DOWN;
    }
    if(ports[row][col - 1] & RIGHT)
    {
        mask |= LEFT;
    }
    return mask;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int rows, cols;
    std::cin >> rows >> cols;
    char grid[MAX + 2][MAX + 2];
    for(int row = 1; row <= rows; row++)
    {
        for(int col = 1; col <= cols; col++)
        {
            std::cin >> grid[row][col];
            for(auto [symbol, mask] : pipes)
            {
                if(grid[row][col] == symbol)
                {
                    ports[row][col] = mask;
                    break;
                }
            }
        }
    }

    // Only a disconnected endpoint can face the missing pipe.
    for(int row = 1; row <= rows; row++)
    {
        for(int col = 1; col <= cols; col++)
        {
            char cell = grid[row][col];
            if((cell == 'M' || cell == 'Z') && incoming(row, col) == 0)
            {
                ports[row][col] = ALL;
            }
        }
    }
    for(int row = 1; row <= rows; row++)
    {
        for(int col = 1; col <= cols; col++)
        {
            if(grid[row][col] != '.')
            {
                continue;
            }
            int required = incoming(row, col);
            for(auto [symbol, mask] : pipes)
            {
                if(required == mask)
                {
                    std::cout << row << ' ' << col << ' ' << symbol << '\n';
                    return 0;
                }
            }
        }
    }
    return 0;
}
