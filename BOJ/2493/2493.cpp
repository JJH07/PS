#include <iostream>
#include <stack>
#include <utility>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::stack<std::pair<int, int>> towers;
    for(int index = 1; index <= n; index++)
    {
        int height;
        std::cin >> height;
        while(!towers.empty() && towers.top().first <= height)
        {
            towers.pop();
        }
        int receiver = towers.empty() ? 0 : towers.top().second;
        towers.push({height, index});
        std::cout << receiver << (index == n ? '\n' : ' ');
    }
    return 0;
}
