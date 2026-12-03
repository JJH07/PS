#include <algorithm>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, prev;
    std::cin >> n >> prev;
    int up = 1, down = 1, best = 1;
    for(int i = 1; i < n; i++)
    {
        int value;
        std::cin >> value;
        up = value >= prev ? up + 1 : 1;
        down = value <= prev ? down + 1 : 1;
        best = std::max(best, std::max(up, down));
        prev = value;
    }
    std::cout << best << '\n';
    return 0;
}
