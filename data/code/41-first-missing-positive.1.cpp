// 解法一：排序后顺序扫描，时间 O(n log n)
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int want = 1;                        // 下一个「应该出现」的正整数
        for (int x : nums) {
            if (x < want) continue;          // 负数、0、重复值都跳过
            if (x > want) break;             // 有序数组里出现断层，want 就是答案
            ++want;
        }
        return want;
    }
};
