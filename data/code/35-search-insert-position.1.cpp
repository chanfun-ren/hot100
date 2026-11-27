// 解法一：线性扫描，时间 O(n)，空间 O(1)
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (nums[i] >= target) {
                return i;                       // 第一个不小于 target 的位置就是答案
            }
        }
        return (int)nums.size();                // 全都比 target 小，插到末尾
    }
};
