#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int query(const std::vector<int> &tree, int node, int start, int end, int right)
{
    if(start > right)
    {
        return 0;
    }
    if(end <= right)
    {
        return tree[node];
    }
    const int mid = (start + end) / 2;
    return query(tree, node * 2, start, mid, right) + query(tree, node * 2 + 1, mid + 1, end, right);
}
void add(std::vector<int> &tree, int node, int start, int end, int index)
{
    tree[node]++;
    if(start == end)
    {
        return;
    }
    const int mid = (start + end) / 2;
    if(index <= mid)
    {
        add(tree, node * 2, start, mid, index);
    }
    else
    {
        add(tree, node * 2 + 1, mid + 1, end, index);
    }
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> rank(n);
    {
        std::vector<std::pair<int, int>> runners(n);
        for(int i = 0; i < n; i++)
        {
            std::cin >> runners[i].first;
            runners[i].second = i;
        }
        std::sort(runners.begin(), runners.end());
        for(int i = 0; i < n; i++)
        {
            rank[runners[i].second] = i;
        }
    }
    int base = 1;
    while(base < n)
    {
        base *= 2;
    }
    std::vector<int> tree(base * 2);
    for(int i = 0; i < n; i++)
    {
        std::cout << 1 + i - query(tree, 1, 0, n - 1, rank[i]) << '\n';
        add(tree, 1, 0, n - 1, rank[i]);
    }
    return 0;
}
