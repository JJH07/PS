#include <climits>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int maxValue = INT_MIN, maxRow = 1, maxCol = 1;
    for(int row = 1; row <= 9; row++)
    {
        for(int col = 1; col <= 9; col++)
        {
            int value;
            std::cin >> value;
            if(value > maxValue)
            {
                maxValue = value;
                maxRow = row;
                maxCol = col;
            }
        }
    }
    std::cout << maxValue << '\n' << maxRow << ' ' << maxCol;
    return 0;
}
