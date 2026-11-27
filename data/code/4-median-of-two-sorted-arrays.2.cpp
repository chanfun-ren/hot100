// 解法二：二分淘汰，直接求第 k 小，时间 O(log(m+n))，空间 O(1)
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int total = (int)nums1.size() + (int)nums2.size();
        if (total % 2 == 1) {
            return kthSmallest(nums1, nums2, total / 2 + 1);
        }
        int leftMid = kthSmallest(nums1, nums2, total / 2);
        int rightMid = kthSmallest(nums1, nums2, total / 2 + 1);
        return (leftMid + rightMid) / 2.0;
    }

private:
    // 求两个升序数组中第 k 小的元素，k 从 1 开始
    int kthSmallest(const vector<int>& a, const vector<int>& b, int k) {
        int i = 0, j = 0;  // a[i..] 与 b[j..] 是还没被淘汰的部分
        while (true) {
            if (i == (int)a.size()) return b[j + k - 1];
            if (j == (int)b.size()) return a[i + k - 1];
            if (k == 1) return min(a[i], b[j]);
            int step = k / 2;
            int ia = min(i + step, (int)a.size()) - 1;  // a 侧第 step 个候选的下标
            int jb = min(j + step, (int)b.size()) - 1;
            if (a[ia] <= b[jb]) {
                k -= ia - i + 1;  // a[i..ia] 这些元素一定排在第 k 名之前
                i = ia + 1;
            } else {
                k -= jb - j + 1;
                j = jb + 1;
            }
        }
    }
};
