// 解法二：哈希集合，只从每段的起点向后扩展，时间 O(n)，空间 O(n)
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> present(nums.begin(), nums.end());  // 去重 + O(1) 查询
        int best = 0;
        for (int x : present) {
            if (present.count(x - 1)) continue;   // 不是起点，交给真正的起点去数
            int y = x;
            while (present.count(y + 1)) ++y;
            best = max(best, y - x + 1);          // 本段为 [x, y]
        }
        return best;
    }
};
