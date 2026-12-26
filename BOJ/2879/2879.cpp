// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> indent(n);
    for(int &tabs : indent)
    {
        std::cin >> tabs;
    }

    int prev = 0, edits = 0;
    for(int tabs : indent)
    {
        int target;
        std::cin >> target;
        int diff = target - tabs;
        if(prev * diff > 0)
        {
            // Extend edits from the previous line in the same direction.
            edits += std::max(0, std::abs(diff) - std::abs(prev));
        }
        else
        {
            edits += std::abs(diff);
        }
        prev = diff;
    }
    std::cout << edits << '\n';
    return 0;
}
