// 解法三：荷兰国旗三指针，一趟扫描，时间 O(n)，空间 O(1)
class Solution {
public:
    void sortColors(vector<int>& nums) {
        // 不变量：[0, low) 全是 0，(high, n-1] 全是 2，[low, mid) 全是 1
        int low = 0;
        int mid = 0;
        int high = (int)nums.size() - 1;
        while (mid <= high) {
            if (nums[mid] == 0) {
                swap(nums[low++], nums[mid++]);   // 换到 mid 的只可能是 1，可以直接前进
            } else if (nums[mid] == 1) {
                ++mid;
            } else {
                swap(nums[mid], nums[high--]);    // 尾部换来的值还没检查，mid 不能动
            }
        }
    }
};
