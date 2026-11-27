// 解法二：值域二分（抽屉原理），时间 O(n log n)，空间 O(1)
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int low = 1, high = (int)nums.size() - 1;  // 候选值域 [1, n]
        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;
            for (int x : nums) {
                if (x <= mid) {
                    ++count;
                }
            }
            // 1..mid 只有 mid 个坑却装了 count 个数，重复值必在左半边
            if (count > mid) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        return low;
    }
};
