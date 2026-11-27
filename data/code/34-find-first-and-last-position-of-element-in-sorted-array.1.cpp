// 解法一：线性扫描，时间 O(n)，空间 O(1)
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int first = -1, last = -1;
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (nums[i] == target) {
                if (first == -1) {
                    first = i;                  // 只记第一次出现
                }
                last = i;                       // 反复覆盖，循环结束时即最后一次
            }
        }
        return {first, last};
    }
};
