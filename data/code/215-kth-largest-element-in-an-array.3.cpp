// 解法三：快速选择 + 三路划分，平均时间 O(n)，空间 O(1)
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int target = k - 1;                    // 按降序看，第 k 大正好落在下标 k-1
        int lo = 0, hi = (int)nums.size() - 1;
        mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
        while (lo < hi) {                      // 区间缩到只剩一个元素时它就是答案
            int pivot = nums[lo + (int)(rng() % (hi - lo + 1))];
            int less = lo, cur = lo, greater = hi;      // [lo,less) 大于基准，(greater,hi] 小于基准
            while (cur <= greater) {
                if (nums[cur] > pivot) swap(nums[less++], nums[cur++]);
                else if (nums[cur] < pivot) swap(nums[cur], nums[greater--]);   // 换过来的元素还没看过
                else ++cur;
            }
            // 此刻 [less,greater] 全部等于基准，答案若落在这里就是它
            if (target < less) hi = less - 1;
            else if (target > greater) lo = greater + 1;
            else return nums[target];
        }
        return nums[lo];
    }
};
