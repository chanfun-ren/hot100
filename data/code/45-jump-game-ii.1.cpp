// 解法一：动态规划，时间 O(n²)，空间 O(n)
class Solution {
public:
    int jump(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> dp(n, n);          // 用 n 当无穷大：最少步数不可能达到 n
        dp[0] = 0;
        // 边只向右，i 递增时 dp[i] 已由所有左侧位置松弛完，是最终值
        for (int i = 0; i < n; ++i) {
            for (int step = 1; step <= nums[i] && i + step < n; ++step) {
                dp[i + step] = min(dp[i + step], dp[i] + 1);
            }
        }
        return dp[n - 1];
    }
};
