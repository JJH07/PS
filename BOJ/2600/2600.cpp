#include <algorithm>
#include <iostream>

constexpr int MAX = 501;
int moves[3], memo[MAX][MAX];

bool canWin(int first, int second)
{
    if(first > second)
    {
        std::swap(first, second);
    }
    int &result = memo[first][second];
    if(result != -1)
    {
        return result;
    }
    result = 0;
    for(int move : moves)
    {
        if(first >= move && !canWin(first - move, second))
        {
            result = 1;
            return true;
        }
        if(second >= move && !canWin(first, second - move))
        {
            result = 1;
            return true;
        }
    }
    return false;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    for(auto &row : memo)
    {
        std::fill(row, row + MAX, -1);
    }
    memo[0][0] = 0;
    for(int &move : moves)
    {
        std::cin >> move;
    }
    for(int i = 0; i < 5; i++)
    {
        int first, second;
        std::cin >> first >> second;
        std::cout << (canWin(first, second) ? "A\n" : "B\n");
    }
    return 0;
}
