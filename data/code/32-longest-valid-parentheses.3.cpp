// 解法三：左右各扫一遍计数，时间 O(n)，空间 O(1)
class Solution {
public:
    int longestValidParentheses(string s) {
        int n = (int)s.size();
        int best = 0;
        // 正向扫：右括号多于左括号时，前缀立刻作废，计数清零
        for (int i = 0, left = 0, right = 0; i < n; ++i) {
            if (s[i] == '(') ++left; else ++right;
            if (right > left) {
                left = 0;
                right = 0;
            } else if (right == left) {
                best = max(best, 2 * right);
            }
        }
        // 反向扫：补上 "(()" 这类左括号多余、正向永远无法配对的情况
        for (int i = n - 1, left = 0, right = 0; i >= 0; --i) {
            if (s[i] == '(') ++left; else ++right;
            if (left > right) {
                left = 0;
                right = 0;
            } else if (left == right) {
                best = max(best, 2 * left);
            }
        }
        return best;
    }
};
