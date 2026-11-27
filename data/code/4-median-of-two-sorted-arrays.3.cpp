// 解法三：在较短数组上二分切分点，时间 O(log min(m,n))，空间 O(1)
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) swap(nums1, nums2);  // 只在短数组上二分，保证 j 不越界
        int m = (int)nums1.size(), n = (int)nums2.size();
        int total = m + n;
        int half = (total + 1) / 2;  // 左半部分应有的元素个数
        int lo = 0, hi = m;          // i 表示从左数组切给左半的个数，可为 0 或 m
        while (lo <= hi) {
            int i = lo + (hi - lo) / 2;
            int j = half - i;
            // 切点在端点时用哨兵兜底，省掉四组边界分支
            int leftA = (i == 0) ? INT_MIN : nums1[i - 1];
            int rightA = (i == m) ? INT_MAX : nums1[i];
            int leftB = (j == 0) ? INT_MIN : nums2[j - 1];
            int rightB = (j == n) ? INT_MAX : nums2[j];
            if (leftA <= rightB && leftB <= rightA) {  // 左半全部不大于右半，切分合法
                if (total % 2 == 1) return max(leftA, leftB);
                return (max(leftA, leftB) + min(rightA, rightB)) / 2.0;
            }
            if (leftA > rightB) hi = i - 1;  // 左数组切多了，i 左移
            else lo = i + 1;                 // 右数组切多了，i 右移
        }
        return 0.0;  // 输入合法时走不到这里
    }
};
