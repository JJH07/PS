#include <algorithm>
#include <iostream>
#include <string>

bool isValid(const std::string &seq)
{
    int size = static_cast<int>(seq.size());
    for(int len = 1; len * 2 <= size; len++)
    {
        auto mid = seq.end() - len;
        if(std::equal(mid - len, mid, mid))
        {
            return false;
        }
    }
    return true;
}
bool build(std::string &seq, int n)
{
    if(static_cast<int>(seq.size()) == n)
    {
        return true;
    }
    for(char digit = '1'; digit <= '3'; digit++)
    {
        seq.push_back(digit);
        if(isValid(seq) && build(seq, n))
        {
            return true;
        }
        seq.pop_back();
    }
    return false;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::string seq;
    seq.reserve(n);
    build(seq, n);
    std::cout << seq << '\n';
    return 0;
}
