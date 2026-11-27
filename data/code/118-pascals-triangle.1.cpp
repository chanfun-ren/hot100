// 解法一：逐行构造，直接依赖上一行，时间 O(numRows²)，空间 O(numRows²)
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> ans;
        if (numRows <= 0) {
            return ans;
        }
        ans.push_back({1});
        for (int i = 1; i < numRows; ++i) {
            vector<int> row(i + 1, 1);          // 首尾先填 1，中间的格子再覆盖
            for (int j = 1; j < i; ++j) {
                row[j] = ans[i - 1][j - 1] + ans[i - 1][j];
            }
            ans.push_back(row);
        }
        return ans;
    }
};
