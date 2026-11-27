// 解法二：哈希计数 + 大小为 k 的小顶堆，时间 O(n log k)，空间 O(n)
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int value : nums) ++freq[value];

        // 小顶堆里按 (频次, 值) 排，堆顶是当前 k 个候选里频次最低的那个，正好用来淘汰
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;
        for (const auto& entry : freq) {
            heap.emplace(entry.second, entry.first);
            if ((int)heap.size() > k) heap.pop();
        }

        vector<int> result;
        result.reserve(k);
        while (!heap.empty()) {
            result.push_back(heap.top().second);
            heap.pop();
        }
        return result;
    }
};
