// 解法二：贪心 + 二分维护 tails，时间 O(n log n)，空间 O(n)
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> tails;   // tails[k]：长度为 k+1 的递增子序列里，最小的那个结尾值
        for (int x : nums) {
            // 严格递增要找第一个 >= x 的位置：把它换成更小的 x，同长度的结尾更优
            auto pos = lower_bound(tails.begin(), tails.end(), x);
            if (pos == tails.end()) {
                tails.push_back(x);      // 比所有结尾都大，说明能拼出更长的子序列
            } else {
                *pos = x;
            }
        }
        return (int)tails.size();        // tails 的长度就是扫过的前缀的 LIS 长度
    }
};
