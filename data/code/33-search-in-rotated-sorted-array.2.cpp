// 解法二：先二分找旋转点，再在对应的有序段里标准二分，时间 O(log n)，空间 O(1)
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int n = (int)nums.size();
        int lo = 0, hi = n - 1;
        while (lo < hi) {                       // 找最小值下标，也就是旋转点
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1;
            else hi = mid;
        }
        int pivot = lo;
        int left = 0, right = n - 1;
        if (target > nums[n - 1]) right = pivot - 1;  // 比末尾还大，只可能在左段
        else left = pivot;                            // 否则落在右段 [pivot, n-1]
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) return mid;
            if (nums[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }
};
