#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int rows, cols;
    std::cin >> rows >> cols;
    std::vector<std::vector<int>> matrix(rows, std::vector<int>(cols));
    for(auto &row : matrix)
    {
        for(int &value : row)
        {
            std::cin >> value;
        }
    }
    for(const auto &row : matrix)
    {
        for(int value : row)
        {
            int other;
            std::cin >> other;
            std::cout << value + other << ' ';
        }
        std::cout << '\n';
    }
    return 0;
}
