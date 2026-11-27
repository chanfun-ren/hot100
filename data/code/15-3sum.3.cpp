// 解法三：排序 + 双指针，时间 O(n²)，空间 O(1)（不计返回结果）
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        int n = (int)nums.size();
        for (int i = 0; i + 2 < n && nums[i] <= 0; ++i) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;   // 第一处去重：跳过相同的最小值
            int left = i + 1, right = n - 1;
            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];
                if (sum < 0) {
                    ++left;                                  // 和太小，只能让左端变大
                } else if (sum > 0) {
                    --right;                                 // 和太大，只能让右端变小
                } else {
                    res.push_back({nums[i], nums[left], nums[right]});
                    // 第二、三处去重：跳过相同的左右端点，再同时向内收缩
                    while (left < right && nums[left] == nums[left + 1]) ++left;
                    while (left < right && nums[right] == nums[right - 1]) --right;
                    ++left;
                    --right;
                }
            }
        }
        return res;
    }
};
