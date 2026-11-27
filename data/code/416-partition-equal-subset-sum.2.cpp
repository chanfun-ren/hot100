// 解法二：一维滚动数组 + 逆序遍历，时间 O(n × target)，空间 O(target)
#include <numeric>

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2 != 0) return false;       // 奇数总和直接判负
        int target = total / 2;
        // reachable[j]：已经处理过的数能否凑出和 j
        vector<char> reachable(target + 1, 0);
        reachable[0] = 1;
        for (int value : nums) {
            // 必须逆序：正序会让 value 在本轮里被反复使用，那就成了完全背包
            for (int j = target; j >= value; --j) {
                if (reachable[j - value]) reachable[j] = 1;
            }
        }
        return reachable[target] != 0;
    }
};
