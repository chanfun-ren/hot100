// 解法二：排序 + 固定第一个数 + 哈希集合，时间 O(n²)，空间 O(n)
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        int n = (int)nums.size();
        for (int i = 0; i + 2 < n && nums[i] <= 0; ++i) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;   // 第一个数去重
            unordered_set<int> seen;                        // i 与 j 之间出现过的值
            for (int j = i + 1; j < n; ++j) {
                int need = -nums[i] - nums[j];
                if (seen.count(need)) {
                    vector<int> triple = {nums[i], need, nums[j]};
                    // 排序后 triple 的坐标为 (i, need, nums[j])，同一 i 下重复命中相邻
                    if (res.empty() || res.back() != triple) {
                        res.push_back(triple);
                    }
                }
                seen.insert(nums[j]);
            }
        }
        return res;
    }
};
