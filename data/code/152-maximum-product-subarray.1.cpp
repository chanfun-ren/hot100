// 解法一：暴力枚举所有连续子数组，时间 O(n²)，空间 O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 0) return 0;
        int best = INT_MIN;
        for (int left = 0; left < n; ++left) {
            long long product = 1;                 // 边扩展右端点边累乘，避免重复计算
            for (int right = left; right < n; ++right) {
                product *= nums[right];
                best = max(best, (int)product);    // 中间量用 long long，回填时一定不会溢出
            }
        }
        return best;
    }
};
