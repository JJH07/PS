#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
constexpr int MAX = 100001;
constexpr long long INF = 1000000000000000000LL;
typedef long long ll;
typedef std::pair<ll, int> pli;
int n;
ll values[MAX], prefix[MAX];
pli tree[MAX * 4];
pli build(int node, int start, int end)
{
    if(start == end)
    {
        return tree[node] = {values[start], start};
    }
    pli left = build(node * 2, start, (start + end) / 2);
    pli right = build(node * 2 + 1, (start + end) / 2 + 1, end);
    return tree[node] = left.first <= right.first ? left : right;
}
pli queryMin(int node, int start, int end, int left, int right)
{
    if(end < left || right < start)
    {
        return {INF, -1};
    }
    if(left <= start && end <= right)
    {
        return tree[node];
    }
    pli l = queryMin(node * 2, start, (start + end) / 2, left, right);
    pli r = queryMin(node * 2 + 1, (start + end) / 2 + 1, end, left, right);
    return l.first <= r.first ? l : r;
}
ll maxScore()
{
    ll best = 0;
    std::vector<std::pair<int, int>> ranges{{1, n}};
    while(!ranges.empty())
    {
        auto [left, right] = ranges.back();
        ranges.pop_back();
        auto [minimum, index] = queryMin(1, 1, n, left, right);
        best = std::max(best, minimum * (prefix[right] - prefix[left - 1]));
        if(index < right)
        {
            ranges.push_back({index + 1, right});
        }
        if(left < index)
        {
            ranges.push_back({left, index - 1});
        }
    }
    return best;
}
int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> n;
    for(int i = 1; i <= n; i++)
    {
        std::cin >> values[i];
        prefix[i] = prefix[i - 1] + values[i];
    }
    build(1, 1, n);
    ll ans = maxScore();
    std::cout << ans << '\n';
    return 0;
}
