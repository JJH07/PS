#include <iostream>
#include <vector>

bool isPrime(int value)
{
    if(value < 2)
    {
        return false;
    }
    if(value % 2 == 0)
    {
        return value == 2;
    }
    for(int divisor = 3; 1LL * divisor * divisor <= value; divisor += 2)
    {
        if(value % divisor == 0)
        {
            return false;
        }
    }
    return true;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> primes{2, 3, 5, 7};
    constexpr int digits[] = {1, 3, 7, 9};
    for(int length = 2; length <= n; length++)
    {
        std::vector<int> next;
        for(int prefix : primes)
        {
            for(int digit : digits)
            {
                int value = prefix * 10 + digit;
                if(isPrime(value))
                {
                    next.push_back(value);
                }
            }
        }
        primes.swap(next);
    }
    for(int prime : primes)
    {
        std::cout << prime << '\n';
    }
    return 0;
}
