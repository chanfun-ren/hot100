// 解法三：双指针，时间 O(n)，空间 O(1)
class Solution {
public:
    int trap(vector<int>& height) {
        int left = 0, right = (int)height.size() - 1;
        int leftMax = 0, rightMax = 0;
        long long total = 0;
        while (left < right) {
            // 矮的一侧水位已定：另一侧必有一根不低于它的柱子兜底
            if (height[left] < height[right]) {
                leftMax = max(leftMax, height[left]);
                total += leftMax - height[left];
                ++left;
            } else {
                rightMax = max(rightMax, height[right]);
                total += rightMax - height[right];
                --right;
            }
        }
        return (int)total;
    }
};
