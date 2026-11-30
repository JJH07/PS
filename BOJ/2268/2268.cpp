//  Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <vector>
#include <utility>

typedef long long ll;
ll querySum(const std::vector<ll> &tree, int node, int start, int end, int left, int right)
{
    if(end < left || right < start)
    {
        return 0;
    }
    if(left <= start && end <= right)
    {
        return tree[node];
    }
    return querySum(tree, node * 2, start, (start + end) / 2, left, right) + querySum(tree, node * 2 + 1, (start + end) / 2 + 1, end, left, right);
}
void update(std::vector<ll> &tree, int node, int start, int end, int index, ll diff)
{
    if(index < start || end < index)
    {
        return;
    }
    tree[node] += diff;
    if(start != end)
    {
        int mid = (start + end) / 2;
        if(index <= mid)
        {
            update(tree, node * 2, start, mid, index, diff);
        }
        else
        {
            update(tree, node * 2 + 1, mid + 1, end, index, diff);
        }
    }
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    int base = 1;
    while(base < n)
    {
        base *= 2;
    }
    std::vector<ll> values(n, 0), tree(base * 2, 0);
    for(int i = 0; i < k; i++)
    {
        int op, first;
        std::cin >> op >> first;
        if(op == 0)
        {
            int second;
            std::cin >> second;
            if(first > second)
            {
                std::swap(first, second);
            }
            std::cout << querySum(tree, 1, 0, n - 1, first - 1, second - 1) << '\n';
        }
        else
        {
            ll second;
            std::cin >> second;
            update(tree, 1, 0, n - 1, first - 1, second - values[first - 1]);
            values[first - 1] = second;
        }
    }
    return 0;
}
