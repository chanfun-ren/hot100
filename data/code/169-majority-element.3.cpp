// 解法三：摩尔投票（Boyer-Moore），时间 O(n)，空间 O(1)
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int candidate = nums[0];
        int votes = 0;
        for (int value : nums) {
            if (votes == 0) {
                candidate = value;          // 之前的候选被抵消光了，换人
            }
            votes += (value == candidate) ? 1 : -1;
        }
        return candidate;                   // 保证存在多数元素，无需二次验证
    }
};
