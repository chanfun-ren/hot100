// 解法一：排序后取下标，时间 O(n log n)，空间 O(log n)
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());   // 升序
        int n = (int)nums.size();
        return nums[n - k];               // 升序第 n-k 个就是降序第 k 个
    }
};
