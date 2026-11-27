// 解法二：从后往前倒推「最后一个能到终点的位置」，时间 O(n)，空间 O(1)
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int last = (int)nums.size() - 1;   // last 及右侧都已被验证可达终点
        for (int i = last - 1; i >= 0; --i) {
            // 从 i 一步就能跨到 last，而 last 能到终点，所以 i 也能
            if (i + nums[i] >= last) last = i;
        }
        return last == 0;
    }
};
