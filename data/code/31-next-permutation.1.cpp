// 解法一：找分界点 + 交换 + 排序后缀，时间 O(n log n)，空间 O(log n)
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = (int)nums.size();
        // 分界点 i：右侧已经取到最大排列，想让整体变大只能抬这一位
        int i = n - 2;
        while (i >= 0 && nums[i] >= nums[i + 1]) {
            --i;
        }
        if (i >= 0) {
            // 抬成「比 nums[i] 大的最小值」，抬多了会跳过合法的下一个排列
            int smallest = i + 1;
            for (int k = i + 1; k < n; ++k) {
                if (nums[k] > nums[i] && nums[k] < nums[smallest]) {
                    smallest = k;
                }
            }
            swap(nums[i], nums[smallest]);
        }
        // 后缀排成升序，新前缀才接得上最小后缀；i 为 -1 时即整段重排回最小排列
        sort(nums.begin() + i + 1, nums.end());
    }
};
