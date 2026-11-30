#include <cstddef>
#include <iostream>
#include <vector>

bool printed[32001];
std::vector<int> prereq[32001];
struct Frame{
    int node;
    std::size_t next;
};

void printOrder(int start)
{
    if(printed[start])
    {
        return;
    }
    std::vector<Frame> stack{{start, 0}};
    while(!stack.empty())
    {
        int node = stack.back().node;
        if(stack.back().next == prereq[node].size())
        {
            printed[node] = true;
            std::cout << node << ' ';
            stack.pop_back();
            continue;
        }
        int next = prereq[node][stack.back().next++];
        if(!printed[next])
        {
            stack.push_back({next, 0});
        }
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int from, to;
        std::cin >> from >> to;
        prereq[to].push_back(from);
    }
    for(int node = 1; node <= n; node++)
    {
        printOrder(node);
    }
    return 0;
}
