//  Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <utility>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long a, b;
    std::cin >> a >> b;
    if(a > b)
    {
        std::swap(a, b);
    }
    long long count = b - a + 1;
    long long sum = a + b;
    if(count % 2 == 0)
    {
        count /= 2;
    }
    else
    {
        sum /= 2;
    }
    std::cout << sum * count << '\n';
    return 0;
}
