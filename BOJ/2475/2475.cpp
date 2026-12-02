#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int sum = 0;
    for(int i = 0; i < 5; i++)
    {
        int value;
        std::cin >> value;
        sum += value * value;
    }
    std::cout << sum % 10 << '\n';
    return 0;
}
