#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int day, total;
    std::cin >> day >> total;
    int aCoef = 1, bCoef = 1;
    for(int i = 4; i <= day; i++)
    {
        int next = aCoef + bCoef;
        aCoef = bCoef;
        bCoef = next;
    }
    for(int first = 1; first <= total / day; first++)
    {
        int remaining = total - first * aCoef;
        if(remaining % bCoef == 0)
        {
            std::cout << first << '\n' << remaining / bCoef;
            break;
        }
    }
    return 0;
}
