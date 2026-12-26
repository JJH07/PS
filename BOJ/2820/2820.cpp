#include <iostream>
#include <vector>

void indexTree(const std::vector<std::vector<int>> &children, std::vector<int> &in, std::vector<int> &out)
{
    std::vector<int> stack;
    stack.reserve(children.size());
    stack.push_back(1);
    int timer = 0;
    while(!stack.empty())
    {
        int id = stack.back();
        if(in[id] == -1)
        {
            in[id] = timer++;
            for(int child : children[id])
            {
                stack.push_back(child);
            }
        }
        else
        {
            out[id] = timer;
            stack.pop_back();
        }
    }
}

class SegmentTree
{
    int size;
    std::vector<long long> delta;

public:
    explicit SegmentTree(int n) : size(n), delta(2 * n) {}

    void add(int left, int right, int amount)
    {
        // Store each change on the nodes covering [left, right).
        left += size;
        right += size;
        while(left < right)
        {
            if(left % 2)
            {
                delta[left++] += amount;
            }
            if(right % 2)
            {
                delta[--right] += amount;
            }
            left /= 2;
            right /= 2;
        }
    }
    long long query(int pos) const
    {
        long long total = 0;
        for(int node = pos + size; node > 0; node /= 2)
        {
            total += delta[node];
        }
        return total;
    }
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long long> salary(n + 1);
    std::vector<std::vector<int>> children(n + 1);
    std::cin >> salary[1];
    for(int id = 2; id <= n; id++)
    {
        int boss;
        std::cin >> salary[id] >> boss;
        children[boss].push_back(id);
    }
    std::vector<int> in(n + 1, -1), out(n + 1);
    indexTree(children, in, out);
    SegmentTree tree(n);
    while(m--)
    {
        char op;
        int id;
        std::cin >> op >> id;
        if(op == 'p')
        {
            int amount;
            std::cin >> amount;
            tree.add(in[id] + 1, out[id], amount);
        }
        else
        {
            std::cout << salary[id] + tree.query(in[id]) << '\n';
        }
    }
    return 0;
}
