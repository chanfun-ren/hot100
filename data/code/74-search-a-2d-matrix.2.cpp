#include <algorithm>

// 解法二：先二分定位行，再在行内二分，时间 O(log m + log n)，空间 O(1)
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int rows = (int)matrix.size();
        int lo = 0, hi = rows - 1, row = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (matrix[mid][0] <= target) {
                row = mid;                      // 最后一个首元素不超过 target 的行
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        if (row == -1) {
            return false;                       // target 比矩阵最小值还小
        }
        return std::binary_search(matrix[row].begin(), matrix[row].end(), target);
    }
};
