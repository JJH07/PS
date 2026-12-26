// Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <vector>

constexpr int CIRCLE = 360;
bool reachable[CIRCLE];
std::vector<int> angles;

void visit(int angle)
{
    if(reachable[angle])
    {
        return;
    }
    reachable[angle] = true;
    for(int step : angles)
    {
        visit((angle + step) % CIRCLE);
        visit((angle - step + CIRCLE) % CIRCLE);
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    angles.resize(n);
    for(int &angle : angles)
    {
        std::cin >> angle;
    }
    visit(0);
    while(k--)
    {
        int target;
        std::cin >> target;
        std::cout << (reachable[target] ? "YES\n" : "NO\n");
    }
    return 0;
}
