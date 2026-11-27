// 解法一：递归 + 记忆化，时间 O(n)，空间 O(n)
class Solution {
public:
    int climbStairs(int n) {
        memo.assign(n + 1, 0);
        return ways(n);
    }

private:
    vector<int> memo;

    // ways(i)：爬到第 i 阶的走法数 = 从 i-1 迈 1 阶 + 从 i-2 迈 2 阶
    // memo 用 0 当「没算过」的哨兵是安全的，因为合法的走法数恒为正
    int ways(int i) {
        if (i <= 2) {
            return i;                       // 1 阶 1 种，2 阶 2 种
        }
        if (memo[i] != 0) {
            return memo[i];
        }
        memo[i] = ways(i - 1) + ways(i - 2);
        return memo[i];
    }
};
