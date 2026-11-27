// 解法一：动态规划标记可达性，时间 O(n²)，空间 O(n)
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = (int)nums.size();
        vector<char> reachable(n, false);
        reachable[0] = true;
        // 边只向右，所以按 i 递增扫描时 reachable[i] 已经是最终结果
        for (int i = 0; i < n; ++i) {
            if (!reachable[i]) continue;
            for (int step = 1; step <= nums[i] && i + step < n; ++step) {
                reachable[i + step] = true;
            }
        }
        return reachable[n - 1];
    }
};
