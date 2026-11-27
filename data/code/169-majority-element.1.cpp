// 解法一：排序后取中位数，时间 O(n log n)，空间 O(log n)
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        // 出现次数 > n/2 的元素必然覆盖下标 n/2 这个位置
        return nums[nums.size() / 2];
    }
};
