// 解法二：回溯 + 原地交换，nums[0..start) 是已定前缀，时间 O(n × n!)，空间 O(n)
class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> result;
        dfs(nums, 0, result);
        return result;
    }

private:
    void dfs(vector<int>& nums, int start, vector<vector<int>>& result) {
        if (start == (int)nums.size()) {
            result.push_back(nums);   // 此时 nums 本身就是一个完整排列
            return;
        }
        for (int i = start; i < (int)nums.size(); ++i) {
            swap(nums[start], nums[i]);       // 把候选换到当前空位，前缀扩一位
            dfs(nums, start + 1, result);
            swap(nums[start], nums[i]);       // 换回来，同层后面的候选才能看到原数组
        }
    }
};
