// 解法三：Kadane 动态规划，时间 O(n)，空间 O(1)
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int best = nums[0];                 // 答案至少含一个元素
        int cur = 0;                        // cur：以当前元素结尾的最大子数组和
        for (int x : nums) {
            cur = max(x, cur + x);          // 前面的积累为负，就不如从 x 重新开始
            best = max(best, cur);
        }
        return best;
    }
};
