// 解法一：逐窗口扫描，时间 O(n·k)，空间 O(1)
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = (int)nums.size();
        vector<int> res;
        for (int left = 0; left + k <= n; ++left) {
            int mx = nums[left];
            for (int i = left + 1; i < left + k; ++i) {
                mx = max(mx, nums[i]);
            }
            res.push_back(mx);
        }
        return res;
    }
};
