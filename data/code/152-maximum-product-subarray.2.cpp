// 解法二：前后缀积双向扫描，时间 O(n)，空间 O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 0) return 0;
        int best = INT_MIN;
        long long product = 1;
        for (int x : nums) {                  // 从左往右：枚举每段无 0 区间的前缀积
            product *= x;
            best = max(best, (int)product);
            if (x == 0) product = 1;          // 0 是分隔符，跨过它重新起算
        }
        product = 1;
        for (int i = n - 1; i >= 0; --i) {    // 从右往左：枚举每段无 0 区间的后缀积
            product *= nums[i];
            best = max(best, (int)product);
            if (nums[i] == 0) product = 1;
        }
        return best;
    }
};
