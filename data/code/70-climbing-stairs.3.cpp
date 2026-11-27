// 解法三：两个变量滚动（推荐），时间 O(n)，空间 O(1)
class Solution {
public:
    int climbStairs(int n) {
        int prev = 1;   // f(i-2)，从 f(0) = 1（原地不动算一种）起步
        int cur = 1;    // f(i-1)，从 f(1) = 1 起步
        for (int i = 2; i <= n; ++i) {
            int next = prev + cur;
            prev = cur;
            cur = next;
        }
        return cur;     // n = 1 时循环不执行，直接返回 f(1) = 1
    }
};
