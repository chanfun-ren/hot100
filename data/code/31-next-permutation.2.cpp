// 解法二：找分界点 + 交换 + 反转后缀（推荐），时间 O(n)，空间 O(1)
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = (int)nums.size();
        // i 右侧整体降序，已是当前能取到的最大后缀，故 nums[i] 是唯一能抬的一位
        int i = n - 2;
        while (i >= 0 && nums[i] >= nums[i + 1]) {
            --i;
        }
        if (i >= 0) {
            // 降序后缀中从右往左第一个大于 nums[i] 的元素，恰好是「最小的更大值」
            int j = n - 1;
            while (nums[j] <= nums[i]) {
                --j;
            }
            swap(nums[i], nums[j]);
        }
        // 交换后后缀仍降序，反转一次即升序，得到新前缀下的最小后缀
        reverse(nums.begin() + i + 1, nums.end());
    }
};
