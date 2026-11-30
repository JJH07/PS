#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> values(m), prev(m), left(m), right(m);
    for(int row = 0; row < n; row++)
    {
        for(int &value : values)
        {
            std::cin >> value;
        }
        if(row == 0)
        {
            prev[0] = values[0];
            for(int col = 1; col < m; col++)
            {
                prev[col] = prev[col - 1] + values[col];
            }
            continue;
        }
        left[0] = prev[0] + values[0];
        for(int col = 1; col < m; col++)
        {
            left[col] = std::max(prev[col], left[col - 1]) + values[col];
        }
        right[m - 1] = prev[m - 1] + values[m - 1];
        for(int col = m - 2; col >= 0; col--)
        {
            right[col] = std::max(prev[col], right[col + 1]) + values[col];
        }
        for(int col = 0; col < m; col++)
        {
            prev[col] = std::max(left[col], right[col]);
        }
    }
    std::cout << prev[m - 1] << '\n';
    return 0;
}
