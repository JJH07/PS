#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int hour, minute, duration;
    std::cin >> hour >> minute >> duration;
    const int total = hour * 60 + minute + duration;
    std::cout << total / 60 % 24 << ' ' << total % 60;
    return 0;
}
