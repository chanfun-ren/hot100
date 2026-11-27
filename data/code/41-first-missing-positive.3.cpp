// 解法三：原地置换，时间 O(n)，空间 O(1)
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i) {
            // 把 nums[i] 换到它该待的桶 nums[nums[i]-1]；重复值靠第二个条件跳出
            while (nums[i] > 0 && nums[i] <= n && nums[nums[i] - 1] != nums[i]) {
                swap(nums[i], nums[nums[i] - 1]);
            }
        }
        for (int i = 0; i < n; ++i) {
            if (nums[i] != i + 1) return i + 1;   // 第一个空出来的桶
        }
        return n + 1;                             // 1..n 全齐，答案是 n+1
    }
};
