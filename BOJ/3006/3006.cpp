#include <iostream>
#include <vector>

std::vector<int> tree;

void build(int node, int left, int right)
{
    tree[node] = right - left + 1;
    if(left == right)
    {
        return;
    }
    int mid = (left + right) / 2;
    build(node * 2, left, mid);
    build(node * 2 + 1, mid + 1, right);
}

// Remove this position and count the remaining elements to its left.
int removeAndCount(int node, int left, int right, int index)
{
    tree[node]--;
    if(left == right)
    {
        return 0;
    }
    int mid = (left + right) / 2;
    if(index <= mid)
    {
        return removeAndCount(node * 2, left, mid, index);
    }
    return tree[node * 2] + removeAndCount(node * 2 + 1, mid + 1, right, index);
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> pos(n + 1);
    for(int i = 1; i <= n; i++)
    {
        int value;
        std::cin >> value;
        pos[value] = i;
    }
    tree.resize(4 * n);
    build(1, 1, n);
    int low = 1, high = n;
    for(int step = 1; step <= n; step++)
    {
        bool takeMin = step % 2 == 1;
        int value = takeMin ? low++ : high--;
        int before = removeAndCount(1, 1, n, pos[value]);
        int moves = takeMin ? before : n - step - before;
        std::cout << moves << '\n';
    }
    return 0;
}
