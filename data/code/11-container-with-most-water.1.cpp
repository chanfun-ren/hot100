// 解法一：暴力枚举所有左右边界，时间 O(n²)，空间 O(1)
class Solution {
public:
    int maxArea(vector<int>& height) {
        int n = (int)height.size();
        int best = 0;
        for (int left = 0; left < n; ++left) {
            for (int right = left + 1; right < n; ++right) {
                int shorter = min(height[left], height[right]);   // 水位由矮的一边决定
                best = max(best, shorter * (right - left));
            }
        }
        return best;
    }
};
