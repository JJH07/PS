// Copyright © 2019 진준호. All rights reserved.

#include <algorithm>
#include <cstdio>
#include <vector>

constexpr int BASE = 10000000;
struct BigInt{
    int len = 1;
    int digits[16] = {};
};

void add(BigInt &sum, const BigInt &value)
{
    const int len = std::max(sum.len, value.len);
    int carry = 0;
    for(int i = 0; i < len; i++)
    {
        int digit = sum.digits[i] + value.digits[i] + carry;
        sum.digits[i] = digit % BASE;
        carry = digit / BASE;
    }
    sum.len = len;
    if(carry != 0)
    {
        sum.digits[sum.len++] = carry;
    }
}
int main()
{
    int n, m;
    std::scanf("%d %d", &n, &m);
    std::vector<BigInt> dp(m + 1);
    dp[0].digits[0] = 1;
    for(int i = 1; i <= n; i++)
    {
        for(int j = std::min(i, m); j >= 1; j--)
        {
            add(dp[j], dp[j - 1]);
        }
    }
    const BigInt &answer = dp[m];
    std::printf("%d", answer.digits[answer.len - 1]);
    for(int i = answer.len - 2; i >= 0; i--)
    {
        std::printf("%07d", answer.digits[i]);
    }
    std::printf("\n");
    return 0;
}
