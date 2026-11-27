// 解法一：辅助数组按目标下标写入，时间 O(n)，空间 O(n)
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = (int)nums.size();
        k %= n;                              // 轮转 n 步等于没动
        vector<int> rotated(n);
        for (int i = 0; i < n; ++i) {
            rotated[(i + k) % n] = nums[i];  // 每个元素一步搬到最终位置
        }
        nums = rotated;                      // 题目要求原地改 nums，必须写回
    }
};
