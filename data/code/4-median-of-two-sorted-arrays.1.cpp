// 解法一：双指针按序弹出到中位，时间 O(m+n)，空间 O(1)
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int m = (int)nums1.size(), n = (int)nums2.size();
        int total = m + n;
        int need = total / 2 + 1;  // 偶数时走到右中位，奇数时正好是中位
        int i = 0, j = 0, last = 0, prev = 0;
        for (int cnt = 0; cnt < need; ++cnt) {
            prev = last;
            if (j == n || (i < m && nums1[i] <= nums2[j])) last = nums1[i++];
            else last = nums2[j++];
        }
        return total % 2 == 1 ? (double)last : (prev + last) / 2.0;
    }
};
