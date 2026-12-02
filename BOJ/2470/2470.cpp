#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

using ll = long long;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<ll> values(n);
    for(ll &value : values)
    {
        std::cin >> value;
    }
    std::sort(values.begin(), values.end());

    int left = 0, right = n - 1;
    ll first = values[left], second = values[right];
    ll bestSum = first + second;
    while(left < right)
    {
        ll sum = values[left] + values[right];
        if(std::abs(sum) < std::abs(bestSum))
        {
            bestSum = sum;
            first = values[left];
            second = values[right];
        }
        if(sum == 0)
        {
            break;
        }
        if(sum < 0)
        {
            left++;
        }
        else
        {
            right--;
        }
    }
    std::cout << first << ' ' << second << '\n';
    return 0;
}
