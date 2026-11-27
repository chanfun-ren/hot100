// 解法三：组合数递推，时间 O(numRows²)，空间 O(1)（不计返回结果）
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> ans(numRows);
        for (int i = 0; i < numRows; ++i) {
            ans[i].resize(i + 1);
            ans[i][0] = 1;
            // 第 i 行就是 (1+x)^i 的系数：C(i, j) = C(i, j-1) * (i-j+1) / j
            // 先乘后除才能保证整除；中间乘积最大约 1.2e9，用 long long 承接后再收窄，放宽 numRows 也不会溢出
            for (int j = 1; j <= i; ++j) {
                ans[i][j] = (long long)ans[i][j - 1] * (i - j + 1) / j;
            }
        }
        return ans;
    }
};
