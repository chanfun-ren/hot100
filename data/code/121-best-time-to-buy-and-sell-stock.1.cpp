// 解法一：暴力枚举买入日与卖出日，时间 O(n²)，空间 O(1)
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int best = 0;
        int n = (int)prices.size();
        for (int buy = 0; buy < n; ++buy) {
            for (int sell = buy + 1; sell < n; ++sell) {
                best = max(best, prices[sell] - prices[buy]);
            }
        }
        return best;
    }
};
