// 解法二：BFS 队列泛洪，时间 O(mn)，空间 O(mn)
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int count = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                ++count;
                queue<pair<int, int>> frontier;
                frontier.emplace(i, j);
                grid[i][j] = '0';          // 入队即标记，防止被多个邻居重复入队
                while (!frontier.empty()) {
                    auto [x, y] = frontier.front();
                    frontier.pop();
                    for (auto& d : dirs) {
                        int nx = x + d[0], ny = y + d[1];
                        if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                        if (grid[nx][ny] != '1') continue;
                        grid[nx][ny] = '0';
                        frontier.emplace(nx, ny);
                    }
                }
            }
        }
        return count;
    }
};
