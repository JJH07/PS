// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, limit;
    std::cin >> n >> limit;
    std::vector<int> cards(n);
    for(int &card : cards)
    {
        std::cin >> card;
    }

    int best = -1;
    for(int i = 0; i < n - 2; i++)
    {
        for(int j = i + 1; j < n - 1; j++)
        {
            int pairSum = cards[i] + cards[j];
            if(pairSum >= limit)
            {
                continue;
            }
            for(int k = j + 1; k < n; k++)
            {
                int sum = pairSum + cards[k];
                if(sum == limit)
                {
                    std::cout << sum << '\n';
                    return 0;
                }
                if(sum < limit)
                {
                    best = std::max(best, sum);
                }
            }
        }
    }
    std::cout << best << '\n';
    return 0;
}
