// 解法二：分治，合并跨中点的情形，时间 O(n log n)，空间 O(log n)
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        return solve(nums, 0, (int)nums.size() - 1);
    }

private:
    int solve(vector<int>& nums, int left, int right) {
        if (left == right) {
            return nums[left];
        }
        int mid = left + (right - left) / 2;
        int bestLeft = solve(nums, left, mid);
        int bestRight = solve(nums, mid + 1, right);

        // 跨中点：以 mid 结尾的最大后缀 + 以 mid+1 开头的最大前缀
        int suffixSum = 0;
        int bestSuffix = nums[mid];         // 初始值取真实元素，避免全负数时取到 0
        for (int i = mid; i >= left; --i) {
            suffixSum += nums[i];
            bestSuffix = max(bestSuffix, suffixSum);
        }
        int prefixSum = 0;
        int bestPrefix = nums[mid + 1];
        for (int i = mid + 1; i <= right; ++i) {
            prefixSum += nums[i];
            bestPrefix = max(bestPrefix, prefixSum);
        }
        return max(max(bestLeft, bestRight), bestSuffix + bestPrefix);
    }
};
