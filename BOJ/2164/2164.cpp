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
    while(cards.size() > 1)
    {
        cards.pop();
        cards.push(cards.front());
        cards.pop();
    }
    std::cout << cards.front() << '\n';
    return 0;
}
