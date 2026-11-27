// 解法一：枚举左端点 + 哈希集合查重，时间 O(n²)，空间 O(min(n, 字符集大小))
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int best = 0;
        int n = (int)s.size();
        for (int left = 0; left < n; ++left) {
            unordered_set<char> window;
            for (int right = left; right < n; ++right) {
                // insert 返回 false 说明该字符在窗口内已出现，左端点再往右也没用
                if (!window.insert(s[right]).second) break;
                best = max(best, right - left + 1);
            }
            if (best >= n - left) break;         // 剩下的长度已经不可能更优
        }
        return best;
    }
};
