// Copyright © 2019 진준호. All rights reserved.

#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> next(n + 1), seen(n + 1);
    std::vector<char> inCycle(n + 1, false);
    for(int i = 1; i <= n; i++)
    {
        std::cin >> next[i];
    }

    int count = 0;
    for(int start = 1; start <= n; start++)
    {
        if(seen[start])
        {
            continue;
        }
        int node = start;
        while(!seen[node])
        {
            seen[node] = start;
            node = next[node];
        }
        if(seen[node] == start)
        {
            int first = node;
            do
            {
                inCycle[node] = true;
                count++;
                node = next[node];
            } while(node != first);
        }
    }
    std::cout << count << '\n';
    for(int i = 1; i <= n; i++)
    {
        if(inCycle[i])
        {
            std::cout << i << '\n';
        }
    }
    return 0;
}
