// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

struct Node{
    int min, max;
};

Node merge(const Node &a, const Node &b)
{
    return {std::min(a.min, b.min), std::max(a.max, b.max)};
}
Node build(const std::vector<int> &values, std::vector<Node> &tree, int node, int start, int end)
{
    if(start == end)
    {
        return tree[node] = {values[start], values[start]};
    }
    const int mid = (start + end) / 2;
    return tree[node] = merge(build(values, tree, node * 2, start, mid), build(values, tree, node * 2 + 1, mid + 1, end));
}
Node query(const std::vector<Node> &tree, int node, int start, int end, int left, int right)
{
    if(left > end || right < start)
    {
        return {INT_MAX, INT_MIN};
    }
    if(left <= start && end <= right)
    {
        return tree[node];
    }
    const int mid = (start + end) / 2;
    return merge(query(tree, node * 2, start, mid, left, right), query(tree, node * 2 + 1, mid + 1, end, left, right));
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    int base = 1;
    while(base < n)
    {
        base *= 2;
    }
    std::vector<int> values(n);
    std::vector<Node> tree(base * 2);
    for(int &value : values)
    {
        std::cin >> value;
    }
    build(values, tree, 1, 0, n - 1);
    for(int i = 0; i < m; i++)
    {
        int left, right;
        std::cin >> left >> right;
        Node result = query(tree, 1, 0, n - 1, left - 1, right - 1);
        std::cout << result.min << ' ' << result.max << '\n';
    }
    return 0;
}
