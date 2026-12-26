#include <iostream>
#include <stack>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, frets;
    std::cin >> n >> frets;
    std::stack<int> strings[7];
    int moves = 0;
    while(n--)
    {
        int line, fret;
        std::cin >> line >> fret;
        auto &pressed = strings[line];
        while(!pressed.empty() && pressed.top() > fret)
        {
            pressed.pop();
            moves++;
        }
        if(pressed.empty() || pressed.top() != fret)
        {
            pressed.push(fret);
            moves++;
        }
    }
    std::cout << moves << '\n';
    return 0;
}
