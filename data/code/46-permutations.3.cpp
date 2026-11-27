// 解法三：排序后用 std::next_permutation 逐排列枚举，时间 O(n × n!)，空间 O(1)（不计结果）
class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        sort(nums.begin(), nums.end());   // 必须从字典序最小的排列起步，否则前面的排列会丢
        vector<vector<int>> result;
        do {
            result.push_back(nums);
        } while (next_permutation(nums.begin(), nums.end()));
        return result;
    }
};
