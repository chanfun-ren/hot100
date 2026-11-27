// 解法二：中心扩展（推荐），时间 O(n²)，空间 O(1)
class Solution {
public:
    string longestPalindrome(string s) {
        int n = (int)s.size();
        int start = 0, best = 1;

        // 从中心向两侧扩，循环停下时 [left+1, right-1] 就是该中心的最长回文
        auto expand = [&](int left, int right) {
            while (left >= 0 && right < n && s[left] == s[right]) {
                --left;
                ++right;
            }
            if (right - left - 1 > best) {
                best = right - left - 1;
                start = left + 1;
            }
        };

        // 回文中心共 2n-1 个：n 个字符中心（奇数长度）+ n-1 个字符间隙（偶数长度）
        for (int center = 0; center < n; ++center) {
            expand(center, center);
            expand(center, center + 1);
        }
        return s.substr(start, best);
    }
};
