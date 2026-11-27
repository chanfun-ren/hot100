// 解法一：单独记录要清零的行和列，时间 O(mn)，空间 O(m+n)
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = (int)matrix.size(), n = (int)matrix[0].size();
        vector<bool> rowZero(m, false), colZero(n, false);
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (matrix[i][j] == 0) {
                    rowZero[i] = true;
                    colZero[j] = true;
                }
            }
        }
        // 标记全部收集完再动手，避免新写出的 0 被误当成原始 0
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (rowZero[i] || colZero[j]) matrix[i][j] = 0;
            }
        }
    }
};
