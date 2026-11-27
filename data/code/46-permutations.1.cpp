// 解法一：回溯 + used 数组，path 记已选数字，时间 O(n × n!)，空间 O(n)
class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> path;
        vector<bool> used(nums.size(), false);
        dfs(nums, used, path, result);
        return result;
    }

private:
    void dfs(const vector<int>& nums, vector<bool>& used, vector<int>& path,
             vector<vector<int>>& result) {
        if (path.size() == nums.size()) {
            result.push_back(path);   // 长度够了，这一支就是一个完整排列
            return;
        }
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (used[i]) continue;    // 已经在路径里的下标不能再选
            used[i] = true;
            path.push_back(nums[i]);
            dfs(nums, used, path, result);
            path.pop_back();          // 撤销，把选择权交还给同层的下一个分支
            used[i] = false;
        }
    }
};
