#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    int count = 0;
    for(int divisor = 1; divisor <= n; divisor++)
    {
        if(n % divisor == 0 && ++count == k)
        {
            std::cout << divisor << '\n';
            return 0;
        }
    }
    std::cout << 0 << '\n';
    return 0;
}
