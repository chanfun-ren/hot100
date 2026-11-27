// 解法二：价格差分上的最大子段和（Kadane），时间 O(n)，空间 O(1)
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int best = 0;      // 历史最大子段和，也就是最大利润
        int ending = 0;    // 必须以今天卖出结尾的最大利润
        for (int i = 1; i < (int)prices.size(); ++i) {
            int diff = prices[i] - prices[i - 1];
            // 之前攒下的利润如果加上今天反而更小，说明前天之前那个买点不值得坚持
            ending = max(diff, ending + diff);
            best = max(best, ending);
        }
        return best;
    }
};
