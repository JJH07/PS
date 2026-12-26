#include <iostream>
#include <string>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::string number;
    std::cin >> n >> k >> number;

    std::string result;
    result.reserve(n);
    for(char digit : number)
    {
        while(k > 0 && !result.empty() && result.back() < digit)
        {
            result.pop_back();
            k--;
        }
        result.push_back(digit);
    }
    result.resize(result.size() - k);
    std::cout << result << '\n';
    return 0;
}
