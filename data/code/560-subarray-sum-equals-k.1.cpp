// 解法一：枚举左右端点累加，时间 O(n²)，空间 O(1)
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int count = 0;
        for (int left = 0; left < (int)nums.size(); ++left) {
            long long sum = 0;
            for (int right = left; right < (int)nums.size(); ++right) {
                sum += nums[right];
                if (sum == k) ++count;
            }
        }
        return count;
    }
};
