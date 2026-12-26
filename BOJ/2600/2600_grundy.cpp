#include <iostream>

constexpr int MAX = 501;
int grundy[MAX];

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int moves[3];
    for(int &move : moves)
    {
        std::cin >> move;
    }
    for(int count = 1; count < MAX; count++)
    {
        bool seen[4] = {};
        for(int move : moves)
        {
            if(count >= move)
            {
                seen[grundy[count - move]] = true;
            }
        }
        for(int value = 0; value < 4; value++)
        {
            if(!seen[value])
            {
                grundy[count] = value;
                break;
            }
        }
    }
    for(int i = 0; i < 5; i++)
    {
        int first, second;
        std::cin >> first >> second;
        std::cout << ((grundy[first] ^ grundy[second]) ? "A\n" : "B\n");
    }
    return 0;
}
