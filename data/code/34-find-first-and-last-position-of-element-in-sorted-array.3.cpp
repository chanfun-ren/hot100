// 解法三：两次二分分别求左右边界，时间 O(log n)，空间 O(1)
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int left = firstIndex(nums, target, false);   // 第一个 >= target
        int right = firstIndex(nums, target, true);   // 第一个 > target
        if (left == right) {
            return {-1, -1};                          // 两个边界重合说明 target 不存在
        }
        return {left, right - 1};
    }

private:
    // strict 为 false 找第一个 >= target，为 true 找第一个 > target；找不到返回 n
    int firstIndex(const vector<int>& nums, int target, bool strict) {
        int lo = 0, hi = (int)nums.size();            // 半开区间 [lo, hi)，hi 可以是 n
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            bool moveRight = strict ? nums[mid] <= target : nums[mid] < target;
            if (moveRight) {
                lo = mid + 1;                         // mid 不满足条件，答案在其右侧
            } else {
                hi = mid;                             // mid 可能是答案，保留在区间里
            }
        }
        return lo;
    }
};
