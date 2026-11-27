// 解法二：前缀和 + 哈希表一次遍历，时间 O(n)，空间 O(n)
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<long long, int> prefixCount;
        prefixCount[0] = 1;              // 空前缀，保证「从下标 0 开始」的子数组被统计到
        long long prefix = 0;
        int count = 0;
        for (int x : nums) {
            prefix += x;
            auto it = prefixCount.find(prefix - k);
            if (it != prefixCount.end()) count += it->second;
            ++prefixCount[prefix];       // 先查后存，避免把当前下标自己算进去
        }
        return count;
    }
};
