// 解法一：二进制位掩码枚举，第 i 位为 1 表示选 nums[i]，时间 O(n × 2ⁿ)，空间 O(n)
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        int n = (int)nums.size();
        vector<vector<int>> result;
        for (int mask = 0; mask < (1 << n); ++mask) {
            vector<int> subset;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) subset.push_back(nums[i]);
            }
            result.push_back(move(subset));   // 每个 mask 恰好对应一个子集
        }
        return result;
    }
};
