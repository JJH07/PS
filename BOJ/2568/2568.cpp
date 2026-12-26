#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> wires(n);
    std::vector<int> level(n), tails;
    std::vector<char> keep(n, false);
    tails.reserve(n);
    for(auto &[first, second] : wires)
    {
        std::cin >> first >> second;
    }
    std::sort(wires.begin(), wires.end());
    for(int i = 0; i < n; i++)
    {
        int value = wires[i].second;
        if(tails.empty() || tails.back() < value)
        {
            tails.push_back(value);
            level[i] = static_cast<int>(tails.size()) - 1;
        }
        else
        {
            auto it = std::lower_bound(tails.begin(), tails.end(), value);
            *it = value;
            level[i] = static_cast<int>(it - tails.begin());
        }
    }
    int target = static_cast<int>(tails.size()) - 1;
    std::cout << n - tails.size() << '\n';
    for(int i = n - 1; i >= 0 && target >= 0; i--)
    {
        if(level[i] == target)
        {
            keep[i] = true;
            target--;
        }
    }
    for(int i = 0; i < n; i++)
    {
        if(!keep[i])
        {
            std::cout << wires[i].first << '\n';
        }
    }
    return 0;
}
