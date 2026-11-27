// 解法一：计数数组，时间 O(n)，空间 O(n)
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        vector<int> count(nums.size(), 0);  // 值域是 1..n，直接拿值当下标
        for (int x : nums) {
            if (++count[x] > 1) {
                return x;                   // 第二次遇到即是重复数
            }
        }
        return -1;                          // 题目保证有解，走不到这里
    }
};
