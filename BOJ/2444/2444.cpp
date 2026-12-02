#include <cstdlib>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    for(int row = 1; row < n * 2; row++)
    {
        const int spaces = std::abs(n - row);
        const int stars = n * 2 - 1 - spaces * 2;
        for(int i = 0; i < spaces; i++)
        {
            std::cout << ' ';
        }
        for(int i = 0; i < stars; i++)
        {
            std::cout << '*';
        }
        std::cout << '\n';
    }
    return 0;
}
