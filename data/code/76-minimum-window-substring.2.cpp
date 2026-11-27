// 解法二：滑动窗口 + missing 计数，时间 O(n)，空间 O(1)
class Solution {
public:
    string minWindow(string s, string t) {
        vector<int> need(128, 0);
        for (char c : t) ++need[c];
        int missing = (int)t.size();       // 还差的字符数，need 为负表示窗口内富余
        int bestLen = INT_MAX, bestStart = 0;
        int left = 0;
        for (int right = 0; right < (int)s.size(); ++right) {
            if (need[s[right]]-- > 0) --missing;   // 这个字符确实还被需要
            while (missing == 0) {                 // 已覆盖，尽力缩短
                if (right - left + 1 < bestLen) {
                    bestLen = right - left + 1;
                    bestStart = left;
                }
                if (++need[s[left]] > 0) ++missing; // 移出的字符是必需的，窗口失效
                ++left;
            }
        }
        return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
    }
};
