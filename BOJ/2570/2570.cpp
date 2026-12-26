#include <algorithm>
#include <iostream>
#include <vector>

constexpr int MAX = 101;
int n, leftId[MAX][MAX], rightId[MAX][MAX];
bool blocked[MAX][MAX];
std::vector<std::vector<int>> adj;
std::vector<int> match, visited;

bool augment(int node, int visitId)
{
    if(visited[node] == visitId)
    {
        return false;
    }
    visited[node] = visitId;
    for(int next : adj[node])
    {
        if(match[next] == 0 || augment(match[next], visitId))
        {
            match[next] = node;
            return true;
        }
    }
    return false;
}
int labelLeft()
{
    int count = 0;
    for(int sum = 2; sum <= n * 2; sum++)
    {
        bool active = false;
        for(int col = std::max(1, sum - n); col <= std::min(n, sum - 1); col++)
        {
            int row = sum - col;
            if(blocked[row][col])
            {
                active = false;
                continue;
            }
            if(!active)
            {
                count++;
                active = true;
            }
            leftId[row][col] = count;
        }
    }
    return count;
}
int labelRight()
{
    int count = 0;
    for(int diag = 1; diag < n * 2; diag++)
    {
        bool active = false;
        for(int row = std::max(1, n + 1 - diag); row <= std::min(n, 2 * n - diag); row++)
        {
            int col = diag + row - n;
            if(blocked[row][col])
            {
                active = false;
                continue;
            }
            if(!active)
            {
                count++;
                active = true;
            }
            rightId[row][col] = count;
        }
    }
    return count;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m;
    std::cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int row, col;
        std::cin >> row >> col;
        blocked[row][col] = true;
    }
    int leftCount = labelLeft();
    int rightCount = labelRight();
    adj.resize(leftCount + 1);
    visited.resize(leftCount + 1);
    match.resize(rightCount + 1);
    for(int row = 1; row <= n; row++)
    {
        for(int col = 1; col <= n; col++)
        {
            if(!blocked[row][col])
            {
                adj[leftId[row][col]].push_back(rightId[row][col]);
            }
        }
    }
    int count = 0;
    for(int node = 1; node <= leftCount; node++)
    {
        if(augment(node, node))
        {
            count++;
        }
    }
    std::cout << count << '\n';
    return 0;
}
