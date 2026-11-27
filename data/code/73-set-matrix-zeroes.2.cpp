// 解法二：首行首列当标记位，时间 O(mn)，空间 O(1)
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = (int)matrix.size(), n = (int)matrix[0].size();
        bool firstRowZero = false, firstColZero = false;
        for (int j = 0; j < n; ++j) firstRowZero |= matrix[0][j] == 0;
        for (int i = 0; i < m; ++i) firstColZero |= matrix[i][0] == 0;

        // 借用第一行、第一列记录「这一列/这一行要不要清零」
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (matrix[i][j] == 0) matrix[i][0] = matrix[0][j] = 0;
            }
        }
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                if (matrix[i][0] == 0 || matrix[0][j] == 0) matrix[i][j] = 0;
            }
        }

        // 第一行、第一列自己最后处理，避免标记位被提前覆盖
        if (firstRowZero) fill(matrix[0].begin(), matrix[0].end(), 0);
        if (firstColZero) {
            for (auto& row : matrix) row[0] = 0;
        }
    }
};
