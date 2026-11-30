//  Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long long> lessons(n);
    long long low = 0, high = 0;
    for(long long &lesson : lessons)
    {
        std::cin >> lesson;
        low = std::max(low, lesson);
        high += lesson;
    }
    while(low <= high)
    {
        long long mid = low + (high - low) / 2;
        int count = 1;
        long long used = 0;
        for(long long lesson : lessons)
        {
            used += lesson;
            if(used > mid)
            {
                used = lesson;
                count++;
                if(count > m)
                {
                    break;
                }
            }
        }
        if(count <= m)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    std::cout << low << '\n';
    return 0;
}
