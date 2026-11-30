#include <iostream>
#include <string>
constexpr int MAX = 1041;
bool composite[MAX];
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    composite[0] = true;
    for(int i = 2; i * i < MAX; i++)
    {
        if(composite[i])
        {
            continue;
        }
        for(int multiple = i * i; multiple < MAX; multiple += i)
        {
            composite[multiple] = true;
        }
    }

    int sum = 0;
    std::string word;
    std::cin >> word;
    for(auto c : word)
    {
        if(c >= 'a' && c <= 'z')
        {
            sum += c - 'a' + 1;
        }
        else
        {
            sum += c - 'A' + 27;
        }
    }
    if(!composite[sum])
    {
        std::cout << "It is a prime word.\n";
    }
    else
    {
        std::cout << "It is not a prime word.\n";
    }
    return 0;
}
