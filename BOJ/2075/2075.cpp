#include <iostream>
#include <queue>
constexpr int MAX = 1500;
struct Entry{
    int row, col, value;
    bool operator<(const Entry &rhs)const{
        return value < rhs.value;
    }
};
int n, grid[MAX][MAX];
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::priority_queue<Entry> pq;
    std::cin >> n;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            std::cin >> grid[i][j];
        }
    }
    for(int i = 0; i < n; i++)
    {
        pq.push({n - 1, i, grid[n - 1][i]});
    }
    for(int i = 1; i < n; i++)
    {
        auto [row, col, v] = pq.top();
        pq.pop();
        if(row > 0)
        {
            pq.push({row - 1, col, grid[row - 1][col]});
        }
    }
    std::cout << pq.top().value << '\n';
    return 0;
}
