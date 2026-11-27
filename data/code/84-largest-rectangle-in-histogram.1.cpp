// 解法一：以每根柱子为高，向两侧暴力扩展，时间 O(n²)，空间 O(1)
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = (int)heights.size();
        int best = 0;
        for (int i = 0; i < n; ++i) {
            int h = heights[i];
            int left = i, right = i;
            while (left > 0 && heights[left - 1] >= h) --left;         // 更矮的柱子挡在前面
            while (right + 1 < n && heights[right + 1] >= h) ++right;  // 更矮的柱子挡在后面
            best = max(best, h * (right - left + 1));
        }
        return best;
    }
};
