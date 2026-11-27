// 解法二：二分收缩区间，时间 O(log n)，空间 O(1)
class Solution {
public:
    int findMin(vector<int>& nums) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {                            // 区间缩到只剩一个元素即答案
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1;  // mid 还在第一段，最小值在右侧
            else hi = mid;                           // mid 已在第二段，nums[mid] 可能是答案
        }
        return nums[lo];
    }
};
