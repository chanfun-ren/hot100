// 解法三：滑动窗口 + 上次出现位置，时间 O(n)，空间 O(1)
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> last(128, -1);               // 每个字符上一次出现的下标
        int best = 0, left = 0;
        for (int right = 0; right < (int)s.size(); ++right) {
            unsigned char ch = s[right];
            // 取 max：上次出现可能已在窗口左边之外，此时 left 不能倒退
            left = max(left, last[ch] + 1);
            last[ch] = right;
            best = max(best, right - left + 1);
        }
        return best;
    }
};
