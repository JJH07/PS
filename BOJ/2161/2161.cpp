#include <iostream>
#include <queue>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::queue<int> cards;
    std::cin >> n;
    for(int i = 1; i <= n; i++)
    {
        cards.push(i);
    }
    while(!cards.empty())
    {
        std::cout << cards.front() << ' ';
        cards.pop();
        if(!cards.empty())
        {
            cards.push(cards.front());
            cards.pop();
        }
    }
    return 0;
}
