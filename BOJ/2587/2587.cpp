#include <algorithm>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int values[5], sum = 0;
    for(int &value : values)
    {
        std::cin >> value;
        sum += value;
    }
    std::sort(values, values + 5);
    std::cout << sum / 5 << '\n' << values[2];
    return 0;
}
