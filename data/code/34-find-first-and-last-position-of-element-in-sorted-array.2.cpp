// 解法二：二分命中后向两侧扩展，平均 O(log n)，最坏 O(n)，空间 O(1)
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int n = (int)nums.size();
        int lo = 0, hi = n - 1, pos = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) {
                lo = mid + 1;
            } else if (nums[mid] > target) {
                hi = mid - 1;
            } else {
                pos = mid;                      // 只保证是 target 中的任意一个
                break;
            }
        }
        if (pos == -1) {
            return {-1, -1};
        }
        int first = pos, last = pos;
        while (first > 0 && nums[first - 1] == target) {
            --first;                            // 全相同的数组会退化成线性
        }
        while (last + 1 < n && nums[last + 1] == target) {
            ++last;
        }
        return {first, last};
    }
};
