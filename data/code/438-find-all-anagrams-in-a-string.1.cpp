// 解法一：枚举每个起点重建计数表，时间 O((n-m+1)·m)，空间 O(1)
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        int n = (int)s.size(), m = (int)p.size();
        vector<int> need(26, 0);
        for (char c : p) ++need[c - 'a'];
        vector<int> res;
        for (int left = 0; left + m <= n; ++left) {
            vector<int> window(26, 0);
            for (int i = left; i < left + m; ++i) {
                ++window[s[i] - 'a'];
            }
            if (window == need) res.push_back(left);
        }
        return res;
    }
};
