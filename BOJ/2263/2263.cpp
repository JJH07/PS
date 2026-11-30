#include <iostream>
#include <vector>

struct Range{
    int inLeft, inRight, postLeft, postRight;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> postorder(n), pos(n + 1);
    for(int i = 0; i < n; i++)
    {
        int node;
        std::cin >> node;
        pos[node] = i;
    }
    for(int &node : postorder)
    {
        std::cin >> node;
    }

    std::vector<Range> stack{{0, n - 1, 0, n - 1}};
    while(!stack.empty())
    {
        auto [inLeft, inRight, postLeft, postRight] = stack.back();
        stack.pop_back();
        int root = postorder[postRight];
        int rootPos = pos[root];
        int leftSize = rootPos - inLeft;
        std::cout << root << ' ';

        if(rootPos < inRight)
        {
            stack.push_back({rootPos + 1, inRight, postLeft + leftSize, postRight - 1});
        }
        if(inLeft < rootPos)
        {
            stack.push_back({inLeft, rootPos - 1, postLeft, postLeft + leftSize - 1});
        }
    }
    return 0;
}
