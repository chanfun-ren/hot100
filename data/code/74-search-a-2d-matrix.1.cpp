// 解法一：从右上角阶梯逼近，时间 O(m + n)，空间 O(1)
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int rows = (int)matrix.size(), cols = (int)matrix[0].size();
        int row = 0, col = cols - 1;            // 右上角：本行最大、本列最小
        while (row < rows && col >= 0) {
            if (matrix[row][col] == target) {
                return true;
            }
            if (matrix[row][col] > target) {
                --col;                          // 这一列往下只会更大，整列排除
            } else {
                ++row;                          // 这一行往左只会更小，整行排除
            }
        }
        return false;
    }
};
