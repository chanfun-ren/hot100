// 解法三：Manacher 马拉车，时间 O(n)，空间 O(n)
class Solution {
public:
    string longestPalindrome(string s) {
        // 插入分隔符后，偶数长度回文也变成以某个字符为中心的奇数长度回文
        string t = "^";
        for (char c : s) {
            t += '#';
            t += c;
        }
        t += "#$";  // 两端哨兵与 # 均不同，while 扩到边界会自动停

        int n = (int)t.size();
        vector<int> radius(n, 0);     // radius[i]：以 i 为中心的回文半径
        int center = 0, right = 0;    // 已探测到的最右回文的中心与右边界
        int bestCenter = 0, bestRadius = 0;

        for (int i = 1; i < n - 1; ++i) {
            if (i < right) {
                // 镜像位置 i' = 2*center - i 的半径给出下界，避免重复劳动
                radius[i] = min(right - i, radius[2 * center - i]);
            }
            while (t[i - radius[i] - 1] == t[i + radius[i] + 1]) {
                ++radius[i];  // 从下界继续暴力扩；right 单调右移保证总代价 O(n)
            }
            if (i + radius[i] > right) {
                center = i;
                right = i + radius[i];
            }
            if (radius[i] > bestRadius) {
                bestRadius = radius[i];
                bestCenter = i;
            }
        }
        // 分隔串里的回文半径恰好等于原串中的回文长度，据此反推起点
        return s.substr((bestCenter - bestRadius) / 2, bestRadius);
    }
};
