#include <iostream>

constexpr int COINS[] = {25, 10, 5, 1};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while(t--)
    {
        int change;
        std::cin >> change;
        for(int coin : COINS)
        {
            std::cout << change / coin << ' ';
            change %= coin;
        }
        std::cout << '\n';
    }
    return 0;
}
