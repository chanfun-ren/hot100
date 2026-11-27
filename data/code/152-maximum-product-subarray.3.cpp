// 解法三：滚动维护「以当前元素结尾」的最大 / 最小乘积，时间 O(n)，空间 O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        if (nums.empty()) return 0;
        long long maxEnd = nums[0];   // 以 nums[i] 结尾的最大乘积
        long long minEnd = nums[0];   // 以 nums[i] 结尾的最小乘积：再乘一个负数，它就是新的最大
        long long best = nums[0];     // 初值必须是首元素，全是负数时才不会返回 0
        for (int i = 1; i < (int)nums.size(); ++i) {
            long long x = nums[i];
            // 两个新值都要用旧值算完再覆盖，否则会互相污染
            long long nextMax = max(x, max(maxEnd * x, minEnd * x));
            long long nextMin = min(x, min(minEnd * x, maxEnd * x));
            maxEnd = nextMax;
            minEnd = nextMin;
            best = max(best, maxEnd);
        }
        return (int)best;
    }
};
