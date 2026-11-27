// 解法三：从右上角出发的阶梯搜索，时间 O(m+n)，空间 O(1)
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        int row = 0;
        int col = (int)matrix[0].size() - 1;   // 右上角：本行最大、本列最小
        while (row < (int)matrix.size() && col >= 0) {
            int value = matrix[row][col];
            if (value == target) return true;
            if (value > target) --col;         // 这一列当前及以下全都更大，整列砍掉
            else ++row;                        // 这一行当前及左侧全都更小，整行砍掉
        }
        return false;
    }
};
