#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

constexpr int MAX = 20001;
int vars, order[MAX], timer, group[MAX], groupCount;
bool finished[MAX];
std::vector<int> adj[MAX];
std::stack<int> stk;

void addEdge(int from, int to)
{
    if(from < 0)
    {
        from = -from + vars;
    }
    if(to < 0)
    {
        to = -to + vars;
    }
    adj[from].push_back(to);
}

int buildScc(int node)
{
    order[node] = ++timer;
    stk.push(node);

    int low = order[node];
    for(int next : adj[node])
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
    if(low == order[node])
    {
        groupCount++;
        while(!stk.empty())
        {
            int top = stk.top();
            stk.pop();
            finished[top] = true;
            group[top] = groupCount;
            if(top == node)
            {
                break;
            }
        }
    }
    return low;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int clauses;
    std::cin >> clauses >> vars;
    for(int i = 0; i < clauses; i++)
    {
        int x, y;
        std::cin >> x >> y;
        addEdge(-x, y);
        addEdge(-y, x);
    }
    for(int node = 1; node <= vars * 2; node++)
    {
        if(order[node] == 0)
        {
            buildScc(node);
        }
    }
    bool possible = true;
    for(int var = 1; var <= vars; var++)
    {
        if(group[var] == group[var + vars])
        {
            possible = false;
            break;
        }
    }
    std::cout << (possible ? "^_^\n" : "OTL\n");
    return 0;
}
