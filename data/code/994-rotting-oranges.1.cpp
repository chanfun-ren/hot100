// 解法一：逐分钟模拟，时间 O(mn·(m+n))，空间 O(1)
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        int minutes = 0;
        while (true) {
            bool changed = false;
            // 先把本轮新腐烂的橘子标成 3，它们本轮不能再传染别人
            for (int i = 0; i < m; ++i) {
                for (int j = 0; j < n; ++j) {
                    if (grid[i][j] != 1) continue;
                    bool infected = (i > 0 && grid[i - 1][j] == 2) ||
                                    (i + 1 < m && grid[i + 1][j] == 2) ||
                                    (j > 0 && grid[i][j - 1] == 2) ||
                                    (j + 1 < n && grid[i][j + 1] == 2);
                    if (infected) {
                        grid[i][j] = 3;
                        changed = true;
                    }
                }
            }
            if (!changed) break;
            for (int i = 0; i < m; ++i) {
                for (int j = 0; j < n; ++j) {
                    if (grid[i][j] == 3) grid[i][j] = 2;
                }
            }
            ++minutes;
        }
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 1) return -1;   // 被空格隔开，永远烂不了
            }
        }
        return minutes;
    }
};
