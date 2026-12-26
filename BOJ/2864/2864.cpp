// Copyright © 2019 진준호. All rights reserved.

#include <iostream>

int replaceDigit(int number, int from, int to)
{
    int result = 0;
    for(int place = 1; number > 0; place *= 10)
    {
        int digit = number % 10;
        result += (digit == from ? to : digit) * place;
        number /= 10;
    }
    return result;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int a, b;
    std::cin >> a >> b;
    int minSum = replaceDigit(a, 6, 5) + replaceDigit(b, 6, 5);
    int maxSum = replaceDigit(a, 5, 6) + replaceDigit(b, 5, 6);
    std::cout << minSum << ' ' << maxSum << '\n';
    return 0;
}
