#include <cmath>
#include <iostream>

using ll = long long;
struct Point{
    ll x, y;
};

ll cross(const Point &a, const Point &b, const Point &c)
{
    return a.x * b.y + b.x * c.y + c.x * a.y - a.y * b.x - b.y * c.x - c.y * a.x;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed;
    std::cout.precision(1);

    int n;
    Point points[10000];
    double area = 0;
    std::cin >> n;
    for(int i = 0; i < n; i++)
    {
        std::cin >> points[i].x >> points[i].y;
    }
    for(int i = 1; i < n - 1; i++)
    {
        area += cross(points[0], points[i], points[i + 1]);
    }
    std::cout << std::fabs(area / 2.0) << '\n';
    return 0;
}
