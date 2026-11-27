// 解法一：枚举左右端点，时间 O(n²)，空间 O(1)
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n = (int)nums.size();
        int best = nums[0];                 // 子数组至少含一个元素，用首元素起手
        for (int left = 0; left < n; ++left) {
            int sum = 0;
            for (int right = left; right < n; ++right) {
                sum += nums[right];         // 边扩右端点边累加，省掉第三层循环
                if (sum > best) {
                    best = sum;
                }
            }
        }
        return best;
    }
};
