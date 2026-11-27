// 解法二：计数排序（两趟扫描），时间 O(n)，空间 O(1)
class Solution {
public:
    void sortColors(vector<int>& nums) {
        int count[3] = {0, 0, 0};
        for (int color : nums) {
            ++count[color];                 // 值域只有 3 个，直接用数组当下标
        }
        int write = 0;
        for (int color = 0; color < 3; ++color) {
            while (count[color]-- > 0) {    // 先比较再自减，减到 0 就停
                nums[write++] = color;
            }
        }
    }
};
