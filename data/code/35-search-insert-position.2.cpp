// 解法二：半开区间二分，时间 O(log n)，空间 O(1)
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size();      // hi 取 n，因为答案可能是 n
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) {
                lo = mid + 1;                   // mid 及左边都不可能是答案
            } else {
                hi = mid;                       // mid 仍可能，保留在区间里
            }
        }
        return lo;
    }
};
