#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> finish(n + 1, 0);
    int answer = 0;
    for(int task = 1; task <= n; task++)
    {
        int duration, count, start = 0;
        std::cin >> duration >> count;
        while(count--)
        {
            int prerequisite;
            std::cin >> prerequisite;
            start = std::max(start, finish[prerequisite]);
        }
        finish[task] = start + duration;
        answer = std::max(answer, finish[task]);
    }
    std::cout << answer << '\n';
    return 0;
}
