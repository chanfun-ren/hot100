// 解法三：单调队列存下标，时间 O(n)，空间 O(k)
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;                       // 下标；对应值从队头到队尾递减
        vector<int> res;
        res.reserve(nums.size() - k + 1);
        for (int i = 0; i < (int)nums.size(); ++i) {
            // 下标 i-k 已在窗口 [i-k+1, i] 之外，且每步最多过期一个
            if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
            // 队尾元素既旧又小，未来不可能再成为最大值，直接丢弃
            while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
            dq.push_back(i);
            if (i >= k - 1) res.push_back(nums[dq.front()]);
        }
        return res;
    }
};
