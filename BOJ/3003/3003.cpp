#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr int pieces[] = {1, 1, 2, 2, 2, 8};
    for(int expected : pieces)
    {
        int count;
        std::cin >> count;
        std::cout << expected - count << ' ';
    }
    return 0;
}
