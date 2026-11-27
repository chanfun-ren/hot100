// 解法二：转置 + 逐行翻转，时间 O(n²)，空间 O(1)
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = (int)matrix.size();
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {   // 只走上三角，每对格子换一次
                swap(matrix[i][j], matrix[j][i]);
            }
        }
        for (auto& row : matrix) {
            reverse(row.begin(), row.end());     // 水平翻转后正好是顺时针 90°
        }
    }
};
