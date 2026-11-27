// 解法一：暴力扫描每个格子，时间 O(m·n)，空间 O(1)
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        for (const auto& row : matrix) {
            for (int value : row) {
                if (value == target) return true;
            }
        }
        return false;
    }
};
