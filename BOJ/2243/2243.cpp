//  Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <vector>
constexpr int FLAVORS = 1000000;

void update(std::vector<int> &tree, int node, int start, int end, int index, int diff)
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
int findKth(const std::vector<int> &tree, int node, int start, int end, int rank)
{
    if(start == end)
    {
        return start;
    }
    if(rank <= tree[node * 2])
    {
        return findKth(tree, node * 2, start, (start + end) / 2, rank);
    }
    else
    {
        return findKth(tree, node * 2 + 1, (start + end) / 2 + 1, end, rank - tree[node * 2]);
    }
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int base = 1;
    while(base < FLAVORS)
    {
        base *= 2;
    }
    std::vector<int> counts(FLAVORS + 1, 0), tree(base * 2, 0);
    int n;
    std::cin >> n;
    for(int i = 0; i < n; i++)
    {
        int type, value;
        std::cin >> type >> value;
        if(type == 1)
        {
            int flavor = findKth(tree, 1, 1, FLAVORS, value);
            std::cout << flavor << '\n';
            update(tree, 1, 1, FLAVORS, flavor, -1);
            counts[flavor]--;
        }
        else
        {
            int diff;
            std::cin >> diff;
            if(counts[value] + diff < 0)
            {
                continue;
            }
            update(tree, 1, 1, FLAVORS, value, diff);
            counts[value] += diff;
        }
    }
    return 0;
}
