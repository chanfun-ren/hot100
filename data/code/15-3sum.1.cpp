// 解法一：三重枚举 + set 去重，时间 O(n³ + k log k)，空间 O(k)
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        set<vector<int>> unique;                 // 自动按字典序排序并去重
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                for (int k = j + 1; k < n; ++k) {
                    if (nums[i] + nums[j] + nums[k] == 0) {
                        vector<int> triple = {nums[i], nums[j], nums[k]};
                        sort(triple.begin(), triple.end());   // 同值不同序视为同一个三元组
                        unique.insert(triple);
                    }
                }
            }
        }
        return vector<vector<int>>(unique.begin(), unique.end());
    }
};
