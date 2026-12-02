#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

constexpr int MAX = 53;
constexpr int MAX_LINE = 2503;
int rowId[MAX][MAX], match[MAX_LINE];
char grid[MAX][MAX];
std::vector<int> adj[MAX_LINE];
bool visited[MAX_LINE];

bool dfs(int row)
{
    if(visited[row])
    {
        return false;
    }
    visited[row] = true;
    for(int col : adj[row])
    {
        if(match[col] == 0 || dfs(match[col]))
        {
            match[col] = row;
            return true;
        }
    }
    return false;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    for(int row = 1; row <= n; row++)
    {
        std::string line;
        std::cin >> line;
        for(int col = 1; col <= m; col++)
        {
            grid[row][col] = line[col - 1];
        }
    }

    int rowCount = 0;
    for(int row = 1; row <= n; row++)
    {
        for(int col = 1; col <= m; col++)
        {
            if(grid[row][col] == '.')
            {
                continue;
            }
            if(grid[row][col - 1] != '*')
            {
                rowCount++;
            }
            rowId[row][col] = rowCount;
        }
    }
    int colCount = 0;
    for(int col = 1; col <= m; col++)
    {
        for(int row = 1; row <= n; row++)
        {
            if(grid[row][col] == '.')
            {
                continue;
            }
            if(grid[row - 1][col] != '*')
            {
                colCount++;
            }
            adj[rowId[row][col]].push_back(colCount);
        }
    }

    int count = 0;
    for(int row = 1; row <= rowCount; row++)
    {
        std::fill(visited + 1, visited + rowCount + 1, false);
        if(dfs(row))
        {
            count++;
        }
    }
    std::cout << count << '\n';
    return 0;
}
