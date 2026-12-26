// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <vector>

struct Brick
{
    int area, height, weight, id;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Brick> bricks(n);
    for(int i = 0; i < n; i++)
    {
        auto &brick = bricks[i];
        std::cin >> brick.area >> brick.height >> brick.weight;
        brick.id = i + 1;
    }
    std::sort(bricks.begin(), bricks.end(), [](const Brick &a, const Brick &b)
    {
        return a.weight < b.weight;
    });

    std::vector<int> dp(n), prev(n, -1);
    int base = 0;
    for(int i = 0; i < n; i++)
    {
        dp[i] = bricks[i].height;
        for(int j = 0; j < i; j++)
        {
            if(bricks[j].area < bricks[i].area && dp[j] + bricks[i].height > dp[i])
            {
                dp[i] = dp[j] + bricks[i].height;
                prev[i] = j;
            }
        }
        if(dp[i] > dp[base])
        {
            base = i;
        }
    }
    std::vector<int> tower;
    for(int i = base; i != -1; i = prev[i])
    {
        tower.push_back(bricks[i].id);
    }
    std::cout << tower.size() << '\n';
    for(auto it = tower.rbegin(); it != tower.rend(); ++it)
    {
        std::cout << *it << '\n';
    }
    return 0;
}
