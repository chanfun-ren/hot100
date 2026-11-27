// 解法二：二分答案 + 定长窗口判定，时间 O(n log n)，空间 O(1)
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = (int)s.size();
        // 判定是否存在长度 len 的无重复子串
        auto feasible = [&](int len) {
            vector<int> cnt(128, 0);
            int repeated = 0;                    // 出现次数 >= 2 的字符种数
            for (int i = 0; i < n; ++i) {
                unsigned char in = s[i];
                if (++cnt[in] == 2) ++repeated;
                if (i >= len) {
                    unsigned char out = s[i - len];
                    if (--cnt[out] == 1) --repeated;
                }
                if (i >= len - 1 && repeated == 0) return true;
            }
            return false;
        };
        int lo = 1, hi = n, best = 0;
        while (lo <= hi) {                       // 合法性对长度单调，可以二分
            int mid = lo + (hi - lo) / 2;
            if (feasible(mid)) {
                best = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return best;
    }
};
