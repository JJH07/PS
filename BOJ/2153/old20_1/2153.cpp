//  Copyright © 2020 진준호. All rights reserved.

#include <iostream>
#include <string>
bool isPrime(int number)
{
    for(int i = 2; i * i <= number; i++)
    {
        if(number % i == 0)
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

    std::string word;
    int sum = 0;

    std::cin >> word;

    for(char ch : word)
    {
        if(ch > 'Z')
        {
            sum += (ch - 'a' + 1);
        }
        else
        {
            sum += (ch - 'A' + 27);
        }
    }

    if(isPrime(sum))
    {
        std::cout << "It is a prime word.\n";
    }
    else
    {
        std::cout << "It is not a prime word.\n";
    }


    return 0;
}
