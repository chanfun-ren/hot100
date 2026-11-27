// 解法一：排序后两两比较，时间 O(n log n)，空间 O(log n)
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        // 排序后相同元素一定相邻，步长 2 扫描，第一个不成对的就是答案
        for (int i = 0; i + 1 < (int)nums.size(); i += 2) {
            if (nums[i] != nums[i + 1]) {
                return nums[i];
            }
        }
        return nums.back();   // 前面全都成对，落单的是最后一个元素
    }
};
