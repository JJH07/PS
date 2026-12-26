#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using Cell = std::pair<int, int>;
constexpr int MAX = 50;
constexpr int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
constexpr int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

int n, houses, height[MAX][MAX];
std::string grid[MAX];
Cell office;

bool canDeliver(int low, int high)
{
    bool visited[MAX][MAX] = {};
    std::queue<Cell> q;
    q.push(office);
    visited[office.first][office.second] = true;
    int delivered = 0;
    while(!q.empty())
    {
        auto [row, col] = q.front();
        q.pop();
        if(grid[row][col] == 'K' && ++delivered == houses)
        {
            return true;
        }
        for(int d = 0; d < 8; d++)
        {
            int r = row + dr[d], c = col + dc[d];
            if(r < 0 || r >= n || c < 0 || c >= n || visited[r][c])
            {
                continue;
            }
            if(low <= height[r][c] && height[r][c] <= high)
            {
                visited[r][c] = true;
                q.emplace(r, c);
            }
        }
    }
    return false;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n;
    for(int row = 0; row < n; row++)
    {
        std::cin >> grid[row];
    }

    std::vector<int> heights;
    heights.reserve(n * n);
    int minRequired = 1'000'000, maxRequired = 0;
    for(int row = 0; row < n; row++)
    {
        for(int col = 0; col < n; col++)
        {
            int h;
            std::cin >> h;
            height[row][col] = h;
            heights.push_back(h);
            if(grid[row][col] == '.')
            {
                continue;
            }
            minRequired = std::min(minRequired, h);
            maxRequired = std::max(maxRequired, h);
            if(grid[row][col] == 'P')
            {
                office = {row, col};
            }
            else
            {
                houses++;
            }
        }
    }
    std::sort(heights.begin(), heights.end());
    heights.erase(std::unique(heights.begin(), heights.end()), heights.end());

    auto low = heights.begin();
    auto high = std::lower_bound(heights.begin(), heights.end(), maxRequired);
    auto stop = std::upper_bound(heights.begin(), heights.end(), minRequired);
    int best = heights.back() - heights.front();
    while(low != stop && high != heights.end())
    {
        if(canDeliver(*low, *high))
        {
            best = std::min(best, *high - *low);
            ++low;
        }
        else
        {
            ++high;
        }
    }
    std::cout << best << '\n';
    return 0;
}
