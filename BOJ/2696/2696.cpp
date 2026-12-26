#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while(t--)
    {
        int m;
        std::cin >> m;
        std::cout << (m + 1) / 2 << '\n';
        std::priority_queue<int> lower;
        std::priority_queue<int, std::vector<int>, std::greater<int>> upper;
        for(int i = 1; i <= m; i++)
        {
            int value;
            std::cin >> value;
            if(lower.size() == upper.size())
            {
                lower.push(value);
            }
            else
            {
                upper.push(value);
            }
            if(!upper.empty() && lower.top() > upper.top())
            {
                int low = lower.top(), high = upper.top();
                lower.pop();
                upper.pop();
                lower.push(high);
                upper.push(low);
            }
            if(i % 2 == 1)
            {
                int count = (i + 1) / 2;
                std::cout << lower.top() << (count % 10 == 0 || i == m ? '\n' : ' ');
            }
        }
    }
    return 0;
}
