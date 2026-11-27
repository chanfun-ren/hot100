// 解法三：两个变量滚动（推荐），时间 O(n)，空间 O(1)
class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0;   // dp[i-2]：前 i-2 间房的最优值
        int prev1 = 0;   // dp[i-1]：前 i-1 间房的最优值
        for (int money : nums) {
            int cur = max(prev1, prev2 + money);   // 不偷这间 vs 偷这间
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;    // 空数组时循环不执行，返回 0
    }
};
