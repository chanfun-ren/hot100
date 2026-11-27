// 解法一：哈希计数 + 全排序，时间 O(n log n)，空间 O(n)
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int value : nums) ++freq[value];

        vector<pair<int, int>> items(freq.begin(), freq.end());   // (值, 频次)
        sort(items.begin(), items.end(), [](const pair<int, int>& left, const pair<int, int>& right) {
            return left.second > right.second;                    // 频次从高到低
        });

        vector<int> result;
        result.reserve(k);
        for (int i = 0; i < k; ++i) result.push_back(items[i].first);
        return result;
    }
};
