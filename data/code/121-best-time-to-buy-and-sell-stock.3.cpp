// 解法三：一次遍历维护历史最低买价，时间 O(n)，空间 O(1)
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = INT_MAX;   // 已经扫过的价格里的最低买价
        int best = 0;
        for (int price : prices) {
            best = max(best, price - minPrice);  // 先按「今天卖出」结算，此时 minPrice 不含今天
            minPrice = min(minPrice, price);     // 再决定今天要不要成为新的买点
        }
        return best;
    }
};
