// 解法二：哈希集合，时间 O(n)，空间 O(n)
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        unordered_set<int> present;
        for (int x : nums) {
            if (x > 0) present.insert(x);    // 只有正整数可能成为答案
        }
        int want = 1;
        while (present.count(want)) ++want;  // 最多查到 n+1，均摊 O(n)
        return want;
    }
};
