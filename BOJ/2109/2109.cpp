#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> jobs(n);
    for(auto &[deadline, pay] : jobs)
    {
        std::cin >> pay >> deadline;
    }
    std::sort(jobs.begin(), jobs.end());
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    int total = 0;
    for(auto [deadline, pay] : jobs)
    {
        if(pq.size() < static_cast<std::size_t>(deadline))
        {
            pq.push(pay);
            total += pay;
        }
        else if(!pq.empty() && pay > pq.top())
        {
            total += pay - pq.top();
            pq.pop();
            pq.push(pay);
        }
    }
    std::cout << total << '\n';
    return 0;
}
