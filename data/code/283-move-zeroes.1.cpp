// 解法一：每个 0 与它后面第一个非零元素交换，时间 O(n²)，空间 O(1)
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i) {
            if (nums[i] != 0) continue;
            int j = i + 1;
            while (j < n && nums[j] == 0) ++j;   // 跳过中间的 0
            if (j == n) break;                   // 后面全是 0，已经就位
            swap(nums[i], nums[j]);
        }
    }
};
