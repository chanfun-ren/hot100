// 解法一：线性扫描取最小值，时间 O(n)，空间 O(1)
class Solution {
public:
    int findMin(vector<int>& nums) {
        int best = nums[0];
        for (int value : nums) {
            best = min(best, value);
        }
        return best;
    }
};
