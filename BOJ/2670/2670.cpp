#include <cmath>
#include <iostream>
#include <string>

struct Product
{
    std::string digits = "0";
    int scale = 1;

    int wholeDigits() const
    {
        return static_cast<int>(digits.size()) - scale;
    }
    void extend(int tenths)
    {
        // Extending a product below one cannot beat a fresh start.
        if(wholeDigits() == 0 || tenths == 0)
        {
            digits = "1";
            scale = 0;
        }
        if(tenths == 10)
        {
            return;
        }
        int carry = 0;
        for(auto it = digits.rbegin(); it != digits.rend(); ++it)
        {
            int value = (*it - '0') * tenths + carry;
            *it = '0' + value % 10;
            carry = value / 10;
        }
        if(carry)
        {
            digits.insert(0, std::to_string(carry));
        }
        scale++;
        while(scale > 0 && digits.size() > 1 && digits.back() == '0')
        {
            digits.pop_back();
            scale--;
        }
    }
    bool operator<(const Product &other) const
    {
        if(wholeDigits() != other.wholeDigits())
        {
            return wholeDigits() < other.wholeDigits();
        }
        return digits < other.digits;
    }
    std::string rounded() const
    {
        std::string result = digits;
        result.resize(wholeDigits() + 4, '0');
        int carry = result.back() >= '5';
        result.pop_back();
        for(auto it = result.rbegin(); carry && it != result.rend(); ++it)
        {
            int value = (*it - '0') + carry;
            *it = '0' + value % 10;
            carry = value / 10;
        }
        if(carry || wholeDigits() == 0)
        {
            result.insert(result.begin(), '0' + carry);
        }
        result.insert(result.end() - 3, '.');
        return result;
    }
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    Product current, best;
    while(n--)
    {
        double value;
        std::cin >> value;
        current.extend(static_cast<int>(std::lround(value * 10)));
        if(best < current)
        {
            best = current;
        }
    }
    std::cout << best.rounded() << '\n';
    return 0;
}
