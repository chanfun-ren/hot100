// 解法二：隐式 BFS 贪心，时间 O(n)，空间 O(1)
class Solution {
public:
    int jump(vector<int>& nums) {
        int jumps = 0;
        int currentEnd = 0;    // 当前这一跳（第 jumps 跳）能覆盖到的最右下标
        int farthest = 0;      // 再跳一次能摸到的最右下标
        // 终点 n-1 不需要再起跳，所以只扫到 n-2
        for (int i = 0; i < (int)nums.size() - 1; ++i) {
            farthest = max(farthest, i + nums[i]);
            if (i == currentEnd) {   // 本层扫完，必须花掉一跳进入下一层
                ++jumps;
                currentEnd = farthest;
            }
        }
        return jumps;
    }
};
