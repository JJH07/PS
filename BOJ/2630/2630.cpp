#include <iostream>

constexpr int MAX = 128;
int paper[MAX][MAX], white, blue;

void countPapers(int row, int col, int size)
{
    int color = paper[row][col];
    for(int r = row; r < row + size; r++)
    {
        for(int c = col; c < col + size; c++)
        {
            if(paper[r][c] != color)
            {
                int half = size / 2;
                countPapers(row, col, half);
                countPapers(row, col + half, half);
                countPapers(row + half, col, half);
                countPapers(row + half, col + half, half);
                return;
            }
        }
    }
    if(color == 0)
    {
        white++;
    }
    else
    {
        blue++;
    }
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    for(int row = 0; row < n; row++)
    {
        for(int col = 0; col < n; col++)
        {
            std::cin >> paper[row][col];
        }
    }
    countPapers(0, 0, n);
    std::cout << white << '\n' << blue << '\n';
    return 0;
}
