#include <iostream>
#include <queue>
#include <utility>

int printOrder()
{
    int n, target;
    std::cin >> n >> target;
    int counts[10]{};
    std::queue<std::pair<int, int>> documents;
    for(int index = 0; index < n; index++)
    {
        int priority;
        std::cin >> priority;
        counts[priority]++;
        documents.push({priority, index});
    }

    int highest = 9, printed = 0;
    while(!documents.empty())
    {
        while(counts[highest] == 0)
        {
            highest--;
        }
        auto [priority, index] = documents.front();
        documents.pop();
        if(priority != highest)
        {
            documents.push({priority, index});
            continue;
        }
        counts[priority]--;
        printed++;
        if(index == target)
        {
            return printed;
        }
    }
    return printed;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int tests;
    std::cin >> tests;
    while(tests--)
    {
        std::cout << printOrder() << '\n';
    }
    return 0;
}
