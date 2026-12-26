#include <iostream>

constexpr int MOD = 1'000'000;
constexpr int PERIOD = 1'500'000;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n;
    std::cin >> n;
    int target = static_cast<int>(n % PERIOD);
    int prev = 0, curr = 1;
    for(int i = 0; i < target; i++)
    {
        int next = (prev + curr) % MOD;
        prev = curr;
        curr = next;
    }
    std::cout << prev << '\n';
    return 0;
}
