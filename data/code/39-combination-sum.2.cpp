// 解法二：排序 + 起点递增 + 剪枝回溯，时间与搜索树节点数同阶，空间 O(target/min)
class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());   // 剪枝成立的前提
        vector<vector<int>> res;
        vector<int> path;
        dfs(candidates, 0, target, path, res);
        return res;
    }

private:
    void dfs(const vector<int>& candidates, int start, int rest, vector<int>& path, vector<vector<int>>& res) {
        if (rest == 0) {                              // 正好凑满，path 就是一个解
            res.push_back(path);
            return;
        }
        for (int i = start; i < (int)candidates.size(); ++i) {
            if (candidates[i] > rest) break;          // 有序：它后面的更大，整段都不可能
            path.push_back(candidates[i]);
            dfs(candidates, i, rest - candidates[i], path, res);   // 传 i 而不是 i+1，同一个数可以再用
            path.pop_back();
        }
    }
};
