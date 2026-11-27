// 解法一：方向数组 + 访问标记，时间 O(mn)，空间 O(mn)
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> ans;
        int m = (int)matrix.size();
        if (m == 0) return ans;
        int n = (int)matrix[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        const int dir[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};  // 右、下、左、上
        int row = 0, col = 0, d = 0;
        for (int step = 0; step < m * n; ++step) {
            ans.push_back(matrix[row][col]);
            visited[row][col] = true;
            int nextRow = row + dir[d][0], nextCol = col + dir[d][1];
            if (nextRow < 0 || nextRow >= m || nextCol < 0 || nextCol >= n ||
                visited[nextRow][nextCol]) {
                d = (d + 1) % 4;                     // 前方不通就右转
                nextRow = row + dir[d][0];
                nextCol = col + dir[d][1];
            }
            row = nextRow;
            col = nextCol;
        }
        return ans;
    }
};
