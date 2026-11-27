// 解法一：按「每个候选值用几次」枚举，不排序也不提前放弃，时间指数级
class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> res;
        vector<int> path;
        dfs(candidates, 0, target, path, res);
        return res;
    }

private:
    void dfs(const vector<int>& candidates, int index, int rest, vector<int>& path, vector<vector<int>>& res) {
        if (rest == 0) {                                 // 恰好凑满，path 里就是一个解
            res.push_back(path);
            return;
        }
        if (index == (int)candidates.size()) return;
        int value = candidates[index];
        int used = 0;                                    // 当前 path 末尾压了几个 value
        for (int count = 0; count * value <= rest; ++count) {
            if (count > 0) {
                path.push_back(value);
                ++used;
            }
            dfs(candidates, index + 1, rest - count * value, path, res);
        }
        for (int i = 0; i < used; ++i) path.pop_back();  // 本层用完，恢复 path
    }
};
