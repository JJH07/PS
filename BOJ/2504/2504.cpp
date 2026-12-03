#include <iostream>
#include <stack>
#include <string>
#include <utility>

int evaluate(const std::string &text)
{
    std::stack<std::pair<char, int>> brackets;
    int value = 0;
    for(char ch : text)
    {
        if(ch == '(' || ch == '[')
        {
            brackets.push({ch, value});
            value = 0;
            continue;
        }
        if(brackets.empty())
        {
            return 0;
        }
        auto [open, prefix] = brackets.top();
        brackets.pop();
        if((open == '(' && ch != ')') || (open == '[' && ch != ']'))
        {
            return 0;
        }
        const int factor = ch == ')' ? 2 : 3;
        value = (value == 0 ? 1 : value) * factor + prefix;
    }
    return brackets.empty() ? value : 0;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    std::cin >> text;
    std::cout << evaluate(text) << '\n';
    return 0;
}
