//  Copyright © 2019 진준호. All rights reserved.

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, sockets, total = 1;

    std::cin >> n;

    while(n--)
    {
        std::cin >> sockets;
        total += sockets - 1;
    }
    std::cout << total << '\n';
    return 0;
}
