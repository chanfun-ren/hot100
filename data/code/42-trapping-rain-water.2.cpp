// 解法二：前后缀最大值数组，时间 O(n)，空间 O(n)
class Solution {
public:
    int trap(vector<int>& height) {
        int n = (int)height.size();
        if (n == 0) return 0;
        vector<int> leftMax(n), rightMax(n);
        leftMax[0] = height[0];
        for (int i = 1; i < n; ++i) {
            leftMax[i] = max(leftMax[i - 1], height[i]);
        }
        rightMax[n - 1] = height[n - 1];
        for (int i = n - 2; i >= 0; --i) {
            rightMax[i] = max(rightMax[i + 1], height[i]);
        }
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            // 山顶处水位差为负，必须与 0 取 max
            total += max(0, min(leftMax[i], rightMax[i]) - height[i]);
        }
        return (int)total;
    }
};
