//  Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <string>

std::string dna;
int dp[501][501];

int minRemoved(int left, int right)
{
    if(left >= right)
    {
        return left == right ? 1 : 0;
    }
    int &result = dp[left][right];
    if(result != -1)
    {
        return result;
    }
    if((dna[left] == 'a' && dna[right] == 't') || (dna[left] == 'g' && dna[right] == 'c'))
    {
        result = minRemoved(left + 1, right - 1);
    }
    else
    {
        result = 1 + std::min(minRemoved(left + 1, right), minRemoved(left, right - 1));
    }
    for(int split = left + 1; split <= right; split++)
    {
        if(dna[split] == 'a' || dna[split] == 'g')
        {
            result = std::min(result, minRemoved(left, split - 1) + minRemoved(split, right));
        }
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    for(auto &row : dp)
    {
        std::fill(row, row + 501, -1);
    }

    std::cin >> dna;
    int length = dna.size();
    std::cout << length - minRemoved(0, length - 1) << '\n';
    return 0;
}
