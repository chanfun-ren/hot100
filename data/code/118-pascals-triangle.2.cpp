// 解法二：单行原地滚动（推荐），时间 O(numRows²)，空间 O(numRows)（不计返回结果）
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> ans;
        vector<int> row;
        for (int i = 0; i < numRows; ++i) {
            row.push_back(1);                   // 新的一行长度加一，行尾就是 1
            // 必须逆序：此时 row[j-1] 还是上一行的旧值，正序会连锁污染
            for (int j = i - 1; j >= 1; --j) {
                row[j] += row[j - 1];
            }
            ans.push_back(row);
        }
        return ans;
    }
};
