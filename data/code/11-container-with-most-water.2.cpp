// 解法二：双指针从两端向中间收，时间 O(n)，空间 O(1)
class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0, right = (int)height.size() - 1;
        int best = 0;
        while (left < right) {
            int shorter = min(height[left], height[right]);
            best = max(best, shorter * (right - left));
            // 移动矮的一边：宽度必然变小，只有换掉短板才可能抬高水位
            if (height[left] < height[right]) {
                ++left;
            } else {
                --right;
            }
        }
        return best;
    }
};
