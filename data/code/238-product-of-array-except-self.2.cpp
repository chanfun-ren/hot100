// 解法二：前缀积与后缀积各存一个数组，时间 O(n)，空间 O(n)
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> prefix(n + 1, 1);        // prefix[i] = nums[0..i-1] 的积
        vector<int> suffix(n + 1, 1);        // suffix[i] = nums[i..n-1] 的积
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] * nums[i];
        }
        for (int i = n - 1; i >= 0; --i) {
            suffix[i] = suffix[i + 1] * nums[i];
        }
        vector<int> answer(n);
        for (int i = 0; i < n; ++i) {
            answer[i] = prefix[i] * suffix[i + 1];
        }
        return answer;
    }
};
