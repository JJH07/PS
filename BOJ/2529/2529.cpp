#include <iostream>
#include <string>

bool search(const std::string &signs, std::string &digits, int used, bool descending)
{
    if(digits.size() == signs.size() + 1)
    {
        return true;
    }
    for(int step = 0; step < 10; step++)
    {
        int digit = descending ? 9 - step : step;
        if(used & (1 << digit))
        {
            continue;
        }
        char ch = '0' + digit;
        if(!digits.empty())
        {
            char sign = signs[digits.size() - 1];
            if((sign == '<' && digits.back() >= ch) || (sign == '>' && digits.back() <= ch))
            {
                continue;
            }
        }
        digits.push_back(ch);
        if(search(signs, digits, used | (1 << digit), descending))
        {
            return true;
        }
        digits.pop_back();
    }
    return false;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::string signs(n, ' ');
    for(char &sign : signs)
    {
        std::cin >> sign;
    }
    std::string maximum, minimum;
    search(signs, maximum, 0, true);
    search(signs, minimum, 0, false);
    std::cout << maximum << '\n' << minimum;
    return 0;
}
