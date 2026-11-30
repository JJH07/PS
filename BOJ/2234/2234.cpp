//  Copyright © 2020 진준호. All rights reserved.

#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

constexpr int dr[4] = {0, -1, 0, 1};
constexpr int dc[4] = {-1, 0, 1, 0};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int rows, cols;
    std::cin >> cols >> rows;
    std::vector<std::vector<int>> walls(rows, std::vector<int>(cols));
    std::vector<std::vector<int>> roomId(rows, std::vector<int>(cols, -1));
    std::vector<int> roomSize;
    std::queue<std::pair<int, int>> q;
    for(auto &row : walls)
    {
        for(int &wall : row)
        {
            std::cin >> wall;
        }
    }
    for(int row = 0; row < rows; row++)
    {
        for(int col = 0; col < cols; col++)
        {
            if(roomId[row][col] != -1)
            {
                continue;
            }
            int id = roomSize.size();
            roomSize.push_back(1);
            roomId[row][col] = id;
            q.push({row, col});
            while(!q.empty())
            {
                auto [r, c] = q.front();
                q.pop();
                for(int dir = 0; dir < 4; dir++)
                {
                    int nr = r + dr[dir], nc = c + dc[dir];
                    if(nr < 0 || nc < 0 || nr >= rows || nc >= cols || roomId[nr][nc] != -1)
                    {
                        continue;
                    }
                    if(walls[r][c] & (1 << dir))
                    {
                        continue;
                    }
                    roomId[nr][nc] = id;
                    roomSize[id]++;
                    q.push({nr, nc});
                }
            }
        }
    }
    int largest = *std::max_element(roomSize.begin(), roomSize.end());
    int merged = -1;
    for(int row = 0; row < rows; row++)
    {
        for(int col = 0; col < cols; col++)
        {
            for(int dir = 2; dir < 4; dir++)
            {
                int nr = row + dr[dir], nc = col + dc[dir];
                if(nr >= rows || nc >= cols || roomId[nr][nc] == roomId[row][col])
                {
                    continue;
                }
                merged = std::max(merged, roomSize[roomId[row][col]] + roomSize[roomId[nr][nc]]);
            }
        }
    }
    std::cout << roomSize.size() << '\n' << largest << '\n' << merged << '\n';
    return 0;
}
