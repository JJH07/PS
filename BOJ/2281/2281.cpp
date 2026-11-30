//  Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, width;
    std::cin >> n >> width;
    std::vector<int> lengths(n);
    for(int &length : lengths)
    {
        std::cin >> length;
    }
    std::vector<int> next(width + 1, 0), curr(width + 1);
    for(int index = n - 1; index >= 0; index--)
    {
        int length = lengths[index];
        for(int used = 0; used <= width; used++)
        {
            int remaining = width - used;
            curr[used] = remaining * remaining + next[length];
            int end = used + (used > 0 ? 1 : 0) + length;
            if(end <= width)
            {
                curr[used] = std::min(curr[used], next[end]);
            }
        }
        curr.swap(next);
    }
    std::cout << next[0] << '\n';
    return 0;
}
