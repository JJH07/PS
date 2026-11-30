#include <iostream>
#include <algorithm>
#include <utility>
#include <vector>
#include <stack>
#include <queue>
constexpr int MAX = 10001;

int n, m, s, t, order[MAX], timer, group[MAX];
bool finished[MAX];
std::vector<int> adj[MAX];
std::vector<std::vector<int>> components;
std::stack<int> stk;

int buildScc(int idx)
{
    order[idx] = ++timer;
    stk.push(idx);

    int low = order[idx];
    for(int next : adj[idx])
    {
        if(order[next] == 0)
        {
            low = std::min(low, buildScc(next));
        }
        else if(!finished[next])
        {
            low = std::min(low, order[next]);
        }
    }
    if(low == order[idx])
    {
        std::vector<int> scc;
        int grp = components.size();
        while(!stk.empty())
        {
            int top = stk.top();
            stk.pop();
            finished[top] = true;
            scc.push_back(top);
            group[top] = grp;
            if(top == idx)
            {
                break;
            }
        }
        components.push_back(std::move(scc));
    }
    return low;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n >> m >> s >> t;
    for(int i = 0; i < m; i++)
    {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
    }
    for(int i = 1; i <= n; i++)
    {
        if(order[i] == 0)
        {
            buildScc(i);
        }
    }

    const int start = group[s], target = group[t];
    const int count = components.size();
    std::vector<std::vector<int>> dag(count);
    for(int node = 1; node <= n; node++)
    {
        for(int next : adj[node])
        {
            if(group[node] != group[next])
            {
                dag[group[node]].push_back(group[next]);
            }
        }
    }
    for(auto &edges : dag)
    {
        std::sort(edges.begin(), edges.end());
        edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
    }
    std::vector<int> dist(count, 0);
    std::queue<std::pair<int, int>> q;
    dist[start] = components[start].size();
    q.push({start, dist[start]});
    while(!q.empty())
    {
        auto [current, cost] = q.front();
        q.pop();
        if(cost < dist[current] || current == target)
        {
            continue;
        }
        for(int next : dag[current])
        {
            int nextCost = cost + static_cast<int>(components[next].size());
            if(nextCost > dist[next])
            {
                dist[next] = nextCost;
                q.push({next, nextCost});
            }
        }
    }
    std::cout << dist[target] << '\n';
    return 0;
}
