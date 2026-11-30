#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> ropes(n);
    for(int &rope : ropes)
    {
        std::cin >> rope;
    }
    std::sort(ropes.begin(), ropes.end());

    int maxWeight = 0;
    for(int i = 0; i < n; i++)
    {
        maxWeight = std::max(maxWeight, ropes[i] * (n - i));
    }
    std::cout << maxWeight;
    return 0;
}
