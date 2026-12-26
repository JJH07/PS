#include <algorithm>
#include <iostream>

constexpr int MAX = 10000;
bool prime[MAX + 1];

void buildPrimes()
{
    std::fill(prime + 2, prime + MAX + 1, true);
    for(int value = 2; value * value <= MAX; value++)
    {
        if(!prime[value])
        {
            continue;
        }
        for(int multiple = value * value; multiple <= MAX; multiple += value)
        {
            prime[multiple] = false;
        }
    }
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int lower, upper;
    std::cin >> lower >> upper;
    buildPrimes();
    int sum = 0, minPrime = -1;
    for(int value = lower; value <= upper; value++)
    {
        if(prime[value])
        {
            sum += value;
            if(minPrime == -1)
            {
                minPrime = value;
            }
        }
    }
    if(minPrime == -1)
    {
        std::cout << "-1\n";
    }
    else
    {
        std::cout << sum << '\n' << minPrime << '\n';
    }
    return 0;
}
