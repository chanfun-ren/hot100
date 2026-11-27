// 解法一：选择排序，时间 O(n²)，空间 O(1)
class Solution {
public:
    void sortColors(vector<int>& nums) {
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i) {
            int minPos = i;
            for (int j = i + 1; j < n; ++j) {
                if (nums[j] < nums[minPos]) {
                    minPos = j;
                }
            }
            swap(nums[i], nums[minPos]);
        }
    }
};
