// 解法二：大根堆 + 懒惰删除，时间 O(n log n)，空间 O(n)
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        priority_queue<pair<int, int>> heap;   // (值, 下标)，默认按值再按下标降序
        vector<int> res;
        res.reserve(nums.size() - k + 1);
        for (int i = 0; i < (int)nums.size(); ++i) {
            heap.push({nums[i], i});
            if (i >= k - 1) {
                // 堆顶可能属于更早的窗口，弹出到堆顶落在 [i-k+1, i] 内为止
                while (heap.top().second <= i - k) heap.pop();
                res.push_back(heap.top().first);
            }
        }
        return res;
    }
};
