// 解法一：枚举左端点并向右扩展，时间 O(n²)，空间 O(1)
class Solution {
public:
    string minWindow(string s, string t) {
        int n = (int)s.size();
        int bestLen = INT_MAX, bestStart = -1;
        for (int left = 0; left < n; ++left) {
            vector<int> need(128, 0);
            for (char c : t) ++need[c];
            int missing = (int)t.size();   // 还差的字符数，按出现次数计
            for (int right = left; right < n; ++right) {
                if (need[s[right]]-- > 0) --missing;
                if (missing == 0) {        // 以 left 开头的最短覆盖串就是当前窗口
                    if (right - left + 1 < bestLen) {
                        bestLen = right - left + 1;
                        bestStart = left;
                    }
                    break;
                }
            }
        }
        return bestStart == -1 ? "" : s.substr(bestStart, bestLen);
    }
};
