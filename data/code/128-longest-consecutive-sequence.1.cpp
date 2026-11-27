// 解法一：排序后扫描相邻差为 1 的段，时间 O(n log n)，空间 O(1)
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        if (nums.empty()) return 0;
        sort(nums.begin(), nums.end());

        int best = 1, run = 1;
        for (int i = 1; i < (int)nums.size(); ++i) {
            if (nums[i] == nums[i - 1]) continue;   // 重复值既不打断也不延长
            if (nums[i] - nums[i - 1] == 1) {
                ++run;
            } else {
                run = 1;                            // 断开，从当前数重新起段
            }
            best = max(best, run);
        }
        return best;
    }
};
