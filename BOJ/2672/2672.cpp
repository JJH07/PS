#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Event
{
    int x, y1, y2, delta;
};

int readTenths()
{
    double value;
    std::cin >> value;
    return static_cast<int>(std::lround(value * 10));
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Event> events;
    events.reserve(2 * n);
    for(int i = 0; i < n; i++)
    {
        int x = readTenths(), y = readTenths();
        int width = readTenths(), height = readTenths();
        events.push_back({x, y, y + height, 1});
        events.push_back({x + width, y, y + height, -1});
    }
    std::sort(events.begin(), events.end(), [](const Event &a, const Event &b)
    {
        return a.x < b.x;
    });

    constexpr int MAX_Y = 20000;
    int cover[MAX_Y] = {};
    int prevX = 0, covered = 0;
    long long area = 0;
    for(const auto &event : events)
    {
        area += 1LL * covered * (event.x - prevX);
        for(int y = event.y1; y < event.y2; y++)
        {
            covered -= (cover[y] > 0);
            cover[y] += event.delta;
            covered += (cover[y] > 0);
        }
        prevX = event.x;
    }
    std::cout << area / 100;
    if(area % 100 != 0)
    {
        std::cout << '.' << std::setfill('0') << std::setw(2) << area % 100;
    }
    std::cout << '\n';
    return 0;
}
