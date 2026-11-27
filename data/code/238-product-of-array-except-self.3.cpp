// 解法三：复用输出数组存左积，再用滚动后缀补齐，时间 O(n)，空间 O(1)
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> answer(n, 1);
        for (int i = 1; i < n; ++i) {
            answer[i] = answer[i - 1] * nums[i - 1];   // 第一趟后 answer[i] 是左积
        }
        int suffix = 1;                                // 滚动记录 nums[i+1..n-1] 的积
        for (int i = n - 1; i >= 0; --i) {
            answer[i] *= suffix;                       // 左积 × 右积 = 除自身以外的积
            suffix *= nums[i];                         // 下一轮的右积把 nums[i] 也算进来
        }
        return answer;
    }
};
