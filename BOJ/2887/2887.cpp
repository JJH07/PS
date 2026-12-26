#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct Edge
{
    int from, to;
    long long cost;
};

std::vector<int> parent;

int findRoot(int node)
{
    if(parent[node] < 0)
    {
        return node;
    }
    return parent[node] = findRoot(parent[node]);
}
bool unite(int a, int b)
{
    a = findRoot(a);
    b = findRoot(b);
    if(a == b)
    {
        return false;
    }
    if(parent[a] > parent[b])
    {
        std::swap(a, b);
    }
    parent[a] += parent[b];
    parent[b] = a;
    return true;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long long, int>> axes[3];
    for(auto &axis : axes)
    {
        axis.reserve(n);
    }
    for(int id = 0; id < n; id++)
    {
        for(auto &axis : axes)
        {
            long long coord;
            std::cin >> coord;
            axis.emplace_back(coord, id);
        }
    }

    std::vector<Edge> edges;
    edges.reserve(3 * (n - 1));
    for(auto &axis : axes)
    {
        std::sort(axis.begin(), axis.end());
        for(int i = 1; i < n; i++)
        {
            auto [prev, from] = axis[i - 1];
            auto [curr, to] = axis[i];
            edges.push_back({from, to, curr - prev});
        }
    }
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b)
    {
        return a.cost < b.cost;
    });

    parent.assign(n, -1);
    long long total = 0;
    int used = 0;
    for(const auto &edge : edges)
    {
        if(unite(edge.from, edge.to))
        {
            total += edge.cost;
            if(++used == n - 1)
            {
                break;
            }
        }
    }
    std::cout << total << '\n';
    return 0;
}
