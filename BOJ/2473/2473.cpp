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

    ll answer[3] = {values[0], values[1], values.back()};
    ll bestSum = answer[0] + answer[1] + answer[2];
    for(int i = 0; i < n - 2 && bestSum != 0; i++)
    {
        int left = i + 1, right = n - 1;
        while(left < right)
        {
            ll sum = values[i] + values[left] + values[right];
            if(std::abs(sum) < std::abs(bestSum))
            {
                bestSum = sum;
                answer[0] = values[i];
                answer[1] = values[left];
                answer[2] = values[right];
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
    }
    std::cout << answer[0] << ' ' << answer[1] << ' ' << answer[2] << '\n';
    return 0;
}
