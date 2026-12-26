// Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <array>
#include <iostream>
#include <utility>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::array<std::pair<int, int>, 8> scores;
    int id = 1;
    for(auto &[score, index] : scores)
    {
        std::cin >> score;
        index = id++;
    }
    std::sort(scores.rbegin(), scores.rend());

    std::array<int, 5> selected;
    int total = 0;
    for(std::size_t i = 0; i < selected.size(); i++)
    {
        total += scores[i].first;
        selected[i] = scores[i].second;
    }
    std::sort(selected.begin(), selected.end());
    std::cout << total << '\n';
    for(int index : selected)
    {
        std::cout << index << ' ';
    }
    return 0;
}
