// 解法三：完全背包式 DP，按候选值顺序拼出所有组合，时间与输出规模同阶
class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        // ways[t]：只用当前及之前处理过的候选值凑出 t 的全部组合
        vector<vector<vector<int>>> ways(target + 1);
        ways[0] = {{}};                    // 和为 0 的空组合，是整张表的种子
        for (int value : candidates) {
            for (int sum = value; sum <= target; ++sum) {
                // sum 从小到大：value 可以被重复使用；外层固定 value 的顺序：不会产生排列重复
                for (const vector<int>& prev : ways[sum - value]) {
                    vector<int> extended = prev;
                    extended.push_back(value);
                    ways[sum].push_back(extended);
                }
            }
        }
        return ways[target];
    }
};
