//  Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <vector>
long long build(const std::vector<long long> &values, std::vector<long long> &tree, int node, int start, int end)
{
    if(start == end)
    {
        return tree[node] = values[start];
    }
    return tree[node] = build(values, tree, node * 2, start, (start + end) / 2) + build(values, tree, node * 2 + 1, (start + end) / 2 + 1, end);
}
long long querySum(const std::vector<long long> &tree, int node, int start, int end, int left, int right)
{
    if(left > end || right < start)
    {
        return 0;
    }
    if(left <= start && end <= right)
    {
        return tree[node];
    }
    return querySum(tree, node * 2, start, (start + end) / 2, left, right) + querySum(tree, node * 2 + 1, (start + end) / 2 + 1, end, left, right);
}
void update(std::vector<long long> &tree, int node, int start, int end, int index, long long diff)
{
    if(start > index || end < index)
    {
        return;
    }
    tree[node] += diff;
    if(start != end)
    {
        const int mid = (start + end) / 2;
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

    int n, m, k;
    std::cin >> n >> m >> k;
    int base = 1;
    while(base < n)
    {
        base *= 2;
    }
    std::vector<long long> values(n), tree(base * 2);
    for(int i = 0; i < n; i++)
    {
        std::cin >> values[i];
    }
    build(values, tree, 1, 0, n - 1);
    for(int i = 0; i < m + k; i++)
    {
        int a;
        std::cin >> a;
        if(a == 1)
        {
            int b;
            long long c;
            std::cin >> b >> c;
            update(tree, 1, 0, n - 1, b - 1, c - values[b - 1]);
            values[b - 1] = c;
        }
        else
        {
            int b, c;
            std::cin >> b >> c;
            std::cout << querySum(tree, 1, 0, n - 1, b - 1, c - 1) << '\n';
        }
    }
    return 0;
}
