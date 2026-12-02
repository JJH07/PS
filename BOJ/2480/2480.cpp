#include <algorithm>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int dice[3];
    std::cin >> dice[0] >> dice[1] >> dice[2];
    std::sort(dice, dice + 3);
    int prize;
    if(dice[0] == dice[2])
    {
        prize = 10000 + dice[0] * 1000;
    }
    else if(dice[0] == dice[1] || dice[1] == dice[2])
    {
        prize = 1000 + dice[1] * 100;
    }
    else
    {
        prize = dice[2] * 100;
    }
    std::cout << prize;
    return 0;
}
