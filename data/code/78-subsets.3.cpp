// 解法三：DFS 回溯，每个节点都是一个子集，时间 O(n × 2ⁿ)，空间 O(n)
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> path;
        dfs(nums, 0, path, result);
        return result;
    }

private:
    void dfs(const vector<int>& nums, int start, vector<int>& path,
             vector<vector<int>>& result) {
        result.push_back(path);   // 进节点就收录，空集在第一层被收进来
        for (int i = start; i < (int)nums.size(); ++i) {
            path.push_back(nums[i]);          // 选 nums[i]
            dfs(nums, i + 1, path, result);   // 只能往后选，天然不重复
            path.pop_back();                  // 撤销，换下一个候选
        }
    }
};
