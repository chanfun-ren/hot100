// 解法二：多源 BFS 分层扩展，时间 O(mn)，空间 O(mn)
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        queue<pair<int, int>> frontier;
        int fresh = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 2) frontier.emplace(i, j);   // 所有腐烂橘子同时起跑
                else if (grid[i][j] == 1) ++fresh;
            }
        }
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int minutes = 0;
        while (!frontier.empty() && fresh > 0) {
            ++minutes;                                        // 进入下一分钟
            for (int sz = (int)frontier.size(); sz > 0; --sz) {   // 只弹上一分钟就烂掉的那层
                auto [x, y] = frontier.front();
                frontier.pop();
                for (auto& d : dirs) {
                    int nx = x + d[0], ny = y + d[1];
                    if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                    if (grid[nx][ny] != 1) continue;
                    grid[nx][ny] = 2;                         // 立刻标记，防止重复入队
                    --fresh;
                    frontier.emplace(nx, ny);
                }
            }
        }
        return fresh == 0 ? minutes : -1;   // 还有没烂的橘子说明被隔开了
    }
};
