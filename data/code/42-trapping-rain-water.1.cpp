// 解法一：逐列暴力扫描两侧最高柱，时间 O(n²)，空间 O(1)
class Solution {
public:
    int trap(vector<int>& height) {
        int n = (int)height.size();
        long long total = 0;                        // 最坏总水量接近 2×10⁹，用 long long 接
        for (int i = 1; i + 1 < n; ++i) {           // 两端外侧无墙，不积水
            int leftMax = 0, rightMax = 0;
            for (int j = 0; j <= i; ++j) leftMax = max(leftMax, height[j]);
            for (int j = i; j < n; ++j) rightMax = max(rightMax, height[j]);
            total += min(leftMax, rightMax) - height[i];
        }
        return (int)total;
    }
};
