// 解法二：记忆化递归，时间 O(amount·k)，空间 O(amount)
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        this->coins = coins;
        limit = amount + 1;                         // 最多用 amount 枚，凑不出就记 limit
        memo.assign(amount + 1, -1);                // -1 表示这个金额还没算过
        int best = dfs(amount);
        return best >= limit ? -1 : best;
    }
private:
    vector<int> memo;
    vector<int> coins;
    int limit = 0;

    int dfs(int rest) {
        if (rest == 0) return 0;
        if (memo[rest] != -1) return memo[rest];
        int best = limit;                           // 初值取哨兵，代表「凑不出」
        for (int c : coins) {
            if (c <= rest) best = min(best, dfs(rest - c) + 1);
        }
        return memo[rest] = best;
    }
};
