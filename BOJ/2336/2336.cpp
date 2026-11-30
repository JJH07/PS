#include <algorithm>
#include <iostream>
#include <vector>

constexpr int INF = 500001;
struct Student{
    int rank2, rank3;
};

int queryMin(const std::vector<int> &tree, int node, int start, int end, int left, int right)
{
    if(end < left || right < start)
    {
        return INF;
    }
    if(left <= start && end <= right)
    {
        return tree[node];
    }
    int mid = (start + end) / 2;
    return std::min(queryMin(tree, node * 2, start, mid, left, right),
                    queryMin(tree, node * 2 + 1, mid + 1, end, left, right));
}

void update(std::vector<int> &tree, int node, int start, int end, int index, int value)
{
    if(index < start || end < index)
    {
        return;
    }
    tree[node] = std::min(tree[node], value);
    if(start != end)
    {
        int mid = (start + end) / 2;
        if(index <= mid)
        {
            update(tree, node * 2, start, mid, index, value);
        }
        else
        {
            update(tree, node * 2 + 1, mid + 1, end, index, value);
        }
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Student> students(n + 1);
    std::vector<int> order(n);
    int base = 1;
    while(base < n)
    {
        base *= 2;
    }
    std::vector<int> tree(base * 2, INF);
    for(int &student : order)
    {
        std::cin >> student;
    }
    for(int rank = 1; rank <= n; rank++)
    {
        int student;
        std::cin >> student;
        students[student].rank2 = rank;
    }
    for(int rank = 1; rank <= n; rank++)
    {
        int student;
        std::cin >> student;
        students[student].rank3 = rank;
    }
    int count = 0;
    for(int student : order)
    {
        auto [rank2, rank3] = students[student];
        if(rank3 < queryMin(tree, 1, 1, n, 1, rank2 - 1))
        {
            count++;
        }
        update(tree, 1, 1, n, rank2, rank3);
    }
    std::cout << count << '\n';
    return 0;
}
