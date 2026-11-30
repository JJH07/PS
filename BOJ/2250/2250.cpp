//  Copyright © 2019 진준호. All rights reserved.

#include <algorithm>
#include <array>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::array<int, 2>> children(n + 1);
    std::vector<bool> hasParent(n + 1, false);
    std::vector<int> minCol(n + 1, n + 1), maxCol(n + 1, 0);
    for(int i = 0; i < n; i++)
    {
        int node, left, right;
        std::cin >> node >> left >> right;
        children[node] = {left, right};
        if(left != -1)
        {
            hasParent[left] = true;
        }
        if(right != -1)
        {
            hasParent[right] = true;
        }
    }
    int root = 1;
    while(hasParent[root])
    {
        root++;
    }

    std::stack<std::pair<int, int>> stk;
    int node = root, level = 1, col = 1;
    while(node != -1 || !stk.empty())
    {
        while(node != -1)
        {
            stk.push({node, level});
            node = children[node][0];
            level++;
        }
        auto [current, depth] = stk.top();
        stk.pop();
        minCol[depth] = std::min(minCol[depth], col);
        maxCol[depth] = col;
        col++;
        node = children[current][1];
        level = depth + 1;
    }

    int bestLevel = 1, maxWidth = 0;
    for(int depth = 1; depth <= n && minCol[depth] != n + 1; depth++)
    {
        int width = maxCol[depth] - minCol[depth] + 1;
        if(width > maxWidth)
        {
            maxWidth = width;
            bestLevel = depth;
        }
    }
    std::cout << bestLevel << ' ' << maxWidth << '\n';
    return 0;
}
