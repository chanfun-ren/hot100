// 解法一：DFS 原地淹没，时间 O(mn)，空间 O(mn)（递归栈最坏深度）
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        int count = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                ++count;              // 发现一座此前没数过的新岛
                sink(grid, i, j);     // 把整块连通陆地抹平，后面不会再被计数
            }
        }
        return count;
    }

private:
    void sink(vector<vector<char>>& grid, int i, int j) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1') return;
        grid[i][j] = '0';   // 就地标记已访问，省掉 visited 数组
        sink(grid, i + 1, j);
        sink(grid, i - 1, j);
        sink(grid, i, j + 1);
        sink(grid, i, j - 1);
    }
};
