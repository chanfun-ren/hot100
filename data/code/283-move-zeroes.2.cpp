// 解法二：快慢指针一趟扫描并交换，时间 O(n)，空间 O(1)
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int slow = 0;                            // 下一个非零元素该落的位置
        for (int fast = 0; fast < (int)nums.size(); ++fast) {
            if (nums[fast] != 0) {
                swap(nums[slow], nums[fast]);    // 换过来的要么是 0，要么是自己
                ++slow;
            }
        }
    }
};
