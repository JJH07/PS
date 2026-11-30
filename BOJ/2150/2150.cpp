#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <utility>

std::stack<int> stk;
int n, m, order[10001], timer;
bool finished[10001];
std::vector<int> adj[10001];
std::vector<std::vector<int>> components;
int dfs(int idx)
{
    order[idx] = ++timer;
    stk.push(idx);

    int low = order[idx];
    for(auto next : adj[idx])
    {
        if(order[next] == 0)
        {
            low = std::min(low, dfs(next));
        }
        else if(!finished[next])
        {
            low = std::min(low, order[next]);
        }
    }

    if(low == order[idx])
    {
        std::vector<int> component;
        while(!stk.empty())
        {
            int top = stk.top();
            stk.pop();
            finished[top] = true;
            component.push_back(top);
            if(idx == top)
            {
                break;
            }
        }
        std::sort(component.begin(), component.end());
        components.push_back(std::move(component));
    }

    return low;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int from, to;
        std::cin >> from >> to;
        if(from == to)
        {
            continue;
        }
        adj[from].push_back(to);
    }
    for(int i = 1; i <= n; i++)
    {
        if(order[i] == 0)
        {
            dfs(i);
        }
    }
    std::sort(components.begin(), components.end());
    std::cout << components.size() << '\n';
    for(const auto &component : components)
    {
        for(int node : component)
        {
            std::cout << node << ' ';
        }
        std::cout << "-1\n";
    }
    return 0;
}
