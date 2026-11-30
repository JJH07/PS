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
    std::vector<std::pair<int, int>> pillars(n);
    for(auto &[position, height] : pillars)
    {
        std::cin >> position >> height;
    }
    std::sort(pillars.begin(), pillars.end());
    auto peak = std::max_element(pillars.begin(), pillars.end(), [](const auto &a, const auto &b) {
        return a.second < b.second;
    });
    int peakIndex = peak - pillars.begin();
    int area = peak->second;
    int height = pillars.front().second;
    for(int i = 1; i <= peakIndex; i++)
    {
        area += height * (pillars[i].first - pillars[i - 1].first);
        height = std::max(height, pillars[i].second);
    }
    height = pillars.back().second;
    for(int i = n - 2; i >= peakIndex; i--)
    {
        area += height * (pillars[i + 1].first - pillars[i].first);
        height = std::max(height, pillars[i].second);
    }
    std::cout << area << '\n';
    return 0;
}
