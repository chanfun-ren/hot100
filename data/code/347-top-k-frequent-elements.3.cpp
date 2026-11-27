// 解法三：哈希计数 + 按频次分桶，时间 O(n)，空间 O(n)
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int value : nums) ++freq[value];

        // 频次只可能落在 1..n，用桶数组代替比较排序：buckets[c] 装所有出现 c 次的元素
        vector<vector<int>> buckets(nums.size() + 1);
        for (const auto& entry : freq) buckets[entry.second].push_back(entry.first);

        vector<int> result;
        result.reserve(k);
        for (int count = (int)nums.size(); count >= 1 && (int)result.size() < k; --count) {
            for (int value : buckets[count]) {
                result.push_back(value);
                if ((int)result.size() == k) break;
            }
        }
        return result;
    }
};
