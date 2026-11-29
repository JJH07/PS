#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k, n;
    std::cin >> k >> n;
    std::vector<int> primes(k);
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    for(int &prime : primes)
    {
        std::cin >> prime;
        pq.push(prime);
    }
    for(int rank = 1; rank < n; rank++)
    {
        int current = pq.top();
        pq.pop();
        for(int prime : primes)
        {
            const long long next = 1LL * current * prime;
            if(next >= INT_MAX)
            {
                break;
            }
            pq.push(static_cast<int>(next));
            // Generate each product only through its smallest prime factor.
            if(current % prime == 0)
            {
                break;
            }
        }
    }
    std::cout << pq.top() << '\n';
    return 0;
}
