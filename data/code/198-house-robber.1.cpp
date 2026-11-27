// 解法一：递归 + 记忆化，时间 O(n)，空间 O(n)（含递归栈）
class Solution {
public:
    int rob(vector<int>& nums) {
        memo.assign(nums.size(), -1);           // 金额非负，-1 可以安全当「没算过」
        return best(nums, (int)nums.size() - 1);
    }

private:
    vector<int> memo;

    // best(i)：只考虑下标 0..i 的房子时能偷到的最大金额
    // 选第 i 间：nums[i] + best(i-2)；不选第 i 间：best(i-1)
    int best(vector<int>& nums, int i) {
        if (i < 0) {
            return 0;
        }
        if (memo[i] != -1) {
            return memo[i];
        }
        memo[i] = max(best(nums, i - 1), best(nums, i - 2) + nums[i]);
        return memo[i];
    }
};
