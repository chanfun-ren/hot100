// 解法一：辅助矩阵，时间 O(n²)，空间 O(n²)
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = (int)matrix.size();
        vector<vector<int>> rotated(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                rotated[j][n - 1 - i] = matrix[i][j];  // 顺时针 90° 的坐标映射
            }
        }
        matrix = rotated;
    }
};
