// 解法二：定长滑动窗口，进出各改一格，时间 O(26n)，空间 O(1)
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        int n = (int)s.size(), m = (int)p.size();
        if (n < m) return {};
        vector<int> need(26, 0), window(26, 0);
        for (char c : p) ++need[c - 'a'];
        for (int i = 0; i < m; ++i) ++window[s[i] - 'a'];
        vector<int> res;
        if (window == need) res.push_back(0);
        for (int right = m; right < n; ++right) {
            ++window[s[right] - 'a'];          // 右边进一个
            --window[s[right - m] - 'a'];      // 左边出一个，窗口长度恒为 m
            if (window == need) res.push_back(right - m + 1);
        }
        return res;
    }
};
