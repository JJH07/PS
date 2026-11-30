#include <deque>
#include <iostream>
#include <utility>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::deque<std::pair<int, int>> balloons;
    std::cin >> n;
    for(int id = 1; id <= n; id++)
    {
        int move;
        std::cin >> move;
        if(move > 0)
        {
            move--;
        }
        balloons.push_back({move, id});
    }
    int index = 0, remaining = n;
    while(remaining > 0)
    {
        if(index < 0 || index >= remaining)
        {
            index = (remaining + index % remaining) % remaining;
        }
        auto [move, id] = balloons[index];
        std::cout << id << ' ';
        balloons.erase(balloons.begin() + index);
        index += move;
        remaining--;
    }
    return 0;
}
