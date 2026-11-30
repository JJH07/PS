#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed;
    std::cout.precision(0);

    constexpr int OFFSET = 4000;
    int n, sum = 0;
    int counts[8001]{};
    std::cin >> n;
    std::vector<int> values(n);
    for(int &value : values)
    {
        std::cin >> value;
        sum += value;
        counts[value + OFFSET]++;
    }
    double average = static_cast<double>(sum) / n;
    if(average > -0.5 && average < 0)
    {
        average = 0;
    }
    std::sort(values.begin(), values.end());

    int mode = 0, maxCount = 0, ties = 0;
    for(int index = 0; index < 8001; index++)
    {
        if(counts[index] == 0)
        {
            continue;
        }
        if(counts[index] > maxCount)
        {
            mode = index - OFFSET;
            maxCount = counts[index];
            ties = 1;
        }
        else if(counts[index] == maxCount && ties < 2)
        {
            mode = index - OFFSET;
            ties++;
        }
    }
    std::cout << average << '\n' << values[n / 2] << '\n'
              << mode << '\n' << values.back() - values.front() << '\n';
    return 0;
}
