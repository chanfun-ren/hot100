// 解法三：并查集合并相邻陆地，时间 O(mn·α(mn))，空间 O(mn)
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        parent_.assign(m * n, -1);
        int count = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '1') {
                    parent_[i * n + j] = i * n + j;   // 每块陆地先各自成岛
                    ++count;
                }
            }
        }
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                int here = i * n + j;
                // 只看右和下，每条边恰好被考虑一次
                if (i + 1 < m && grid[i + 1][j] == '1' && unite(here, (i + 1) * n + j)) --count;
                if (j + 1 < n && grid[i][j + 1] == '1' && unite(here, here + 1)) --count;
            }
        }
        return count;
    }

private:
    vector<int> parent_;   // 只在陆地格上有意义，-1 表示水

    int find(int x) {
        while (parent_[x] != x) {
            parent_[x] = parent_[parent_[x]];   // 路径减半
            x = parent_[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;   // 本来就同属一座岛
        parent_[rb] = ra;
        return true;
    }
};
