#include <algorithm>
#include <iostream>
#include <string>

long long dp[32][32];

long long countWays(int length, int maxOnes)
{
    if(length == 0 || maxOnes == 0)
    {
        return 1;
    }
    long long &result = dp[length][maxOnes];
    if(result == -1)
    {
        result = countWays(length - 1, maxOnes) + countWays(length - 1, maxOnes - 1);
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    for(auto &row : dp)
    {
        std::fill(row, row + 32, -1);
    }

    int length, maxOnes;
    long long rank;
    std::cin >> length >> maxOnes >> rank;
    while(length > 0)
    {
        if(maxOnes == 0)
        {
            std::cout << std::string(length, '0');
            break;
        }
        long long zeroCount = countWays(length - 1, maxOnes);
        if(rank > zeroCount)
        {
            std::cout << '1';
            rank -= zeroCount;
            maxOnes--;
        }
        else
        {
            std::cout << '0';
        }
        length--;
    }
    return 0;
}
