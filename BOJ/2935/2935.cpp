// Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <string>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string a, b;
    char op;
    std::cin >> a >> op >> b;
    if(op == '*')
    {
        std::cout << '1' << std::string(a.size() + b.size() - 2, '0');
    }
    else
    {
        if(a.size() < b.size())
        {
            a.swap(b);
        }
        // Both operands are powers of ten, so only one digit changes.
        ++a[a.size() - b.size()];
        std::cout << a;
    }
    return 0;
}
