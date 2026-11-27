// 解法三：分层四元组轮换，时间 O(n²)，空间 O(1)
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = (int)matrix.size();
        for (int layer = 0; layer < n / 2; ++layer) {
            int first = layer, last = n - 1 - layer;
            for (int j = first; j < last; ++j) {
                int offset = j - first;
                int top = matrix[first][j];                                  // 暂存上边
                matrix[first][j] = matrix[last - offset][first];              // 左 -> 上
                matrix[last - offset][first] = matrix[last][last - offset];   // 下 -> 左
                matrix[last][last - offset] = matrix[j][last];                // 右 -> 下
                matrix[j][last] = top;                                        // 上 -> 右
            }
        }
    }
};
