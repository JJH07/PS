#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while(t--)
    {
        int n, m;
        std::cin >> n;
        std::vector<int> numbers(n);
        for(int &value : numbers)
        {
            std::cin >> value;
        }
        std::sort(numbers.begin(), numbers.end());
        std::cin >> m;
        while(m--)
        {
            int target;
            std::cin >> target;
            std::cout << std::binary_search(numbers.begin(), numbers.end(), target) << '\n';
        }
    }
    return 0;
}
