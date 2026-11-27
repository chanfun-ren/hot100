// 解法三：把 i -> nums[i] 看成有向图，重复数就是环入口（推荐），时间 O(n)，空间 O(1)
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int slow = 0, fast = 0;
        do {
            slow = nums[slow];        // 慢指针一步
            fast = nums[nums[fast]];  // 快指针两步，必须一次取到位
        } while (slow != fast);       // 相遇只说明进了环
        slow = 0;                     // 下标 0 没有入边、不在环上，从起点重走
        while (slow != fast) {        // 同速前进，第二次相遇点就是环入口
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;
    }
};
