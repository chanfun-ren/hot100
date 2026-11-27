// 解法一：二维 0/1 背包，时间 O(n × target)，空间 O(n × target)
#include <numeric>

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2 != 0) return false;          // 总和是奇数，永远分不出相等的两半
        int target = total / 2;
        int n = (int)nums.size();
        // canMake[i][j]：只考虑前 i 个数，能否凑出和 j
        vector<vector<bool>> canMake(n + 1, vector<bool>(target + 1, false));
        for (int i = 0; i <= n; ++i) canMake[i][0] = true;   // 一个都不选就能凑出 0
        for (int i = 1; i <= n; ++i) {
            int value = nums[i - 1];
            for (int j = 1; j <= target; ++j) {
                canMake[i][j] = canMake[i - 1][j];           // 情况一：不选 value
                if (j >= value && canMake[i - 1][j - value]) {
                    canMake[i][j] = true;                    // 情况二：选 value，余下的和交给前 i-1 个数
                }
            }
        }
        return canMake[n][target];
    }
};
