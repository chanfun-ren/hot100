// 解法二：每行内部有序，逐行二分，时间 O(m·log n)，空间 O(1)
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        for (const auto& row : matrix) {
            // 行内升序，lower_bound 落在第一个不小于 target 的位置
            auto it = lower_bound(row.begin(), row.end(), target);
            if (it != row.end() && *it == target) return true;
            // 该行首元素已大于 target 时，下面所有行只会更大，可以整体收工
            if (!row.empty() && row.front() > target) break;
        }
        return false;
    }
};
