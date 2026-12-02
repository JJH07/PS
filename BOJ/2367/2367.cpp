#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>

constexpr int MAX = 302;
constexpr int SOURCE = 0, SINK = MAX - 1, FOOD_OFFSET = 200;
int capacity[MAX][MAX], flow[MAX][MAX];
std::vector<int> adj[MAX];

void addEdge(int from, int to, int cap)
{
    capacity[from][to] = cap;
    adj[from].push_back(to);
    adj[to].push_back(from);
}
int maxFlow()
{
    int total = 0;
    while(true)
    {
        int parent[MAX];
        std::fill(parent, parent + MAX, -1);
        parent[SOURCE] = SOURCE;
        std::queue<int> q;
        q.push(SOURCE);
        while(!q.empty() && parent[SINK] == -1)
        {
            int node = q.front();
            q.pop();
            for(int next : adj[node])
            {
                if(parent[next] == -1 && capacity[node][next] > flow[node][next])
                {
                    parent[next] = node;
                    q.push(next);
                    if(next == SINK)
                    {
                        break;
                    }
                }
            }
        }
        if(parent[SINK] == -1)
        {
            break;
        }
        int amount = INT_MAX;
        for(int node = SINK; node != SOURCE; node = parent[node])
        {
            amount = std::min(amount, capacity[parent[node]][node] - flow[parent[node]][node]);
        }
        for(int node = SINK; node != SOURCE; node = parent[node])
        {
            flow[parent[node]][node] += amount;
            flow[node][parent[node]] -= amount;
        }
        total += amount;
    }
    return total;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k, d;
    std::cin >> n >> k >> d;
    for(int food = 1; food <= d; food++)
    {
        int cap;
        std::cin >> cap;
        addEdge(food + FOOD_OFFSET, SINK, cap);
    }
    for(int person = 1; person <= n; person++)
    {
        addEdge(SOURCE, person, k);
        int count;
        std::cin >> count;
        while(count--)
        {
            int food;
            std::cin >> food;
            addEdge(person, food + FOOD_OFFSET, 1);
        }
    }
    std::cout << maxFlow() << '\n';
    return 0;
}
