// 解法三：维护最远可达下标，时间 O(n)，空间 O(1)
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int furthest = 0;                    // 已确认可达的下标里，能跳到的最远处
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (i > furthest) return false;  // i 断了，它右边只会更远，全部不可达
            furthest = max(furthest, i + nums[i]);
        }
        return true;
    }
};
