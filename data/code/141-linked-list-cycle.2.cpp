// 解法二：快慢指针（Floyd 判圈），时间 O(n)，空间 O(1)
class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* slow = head;
        ListNode* fast = head;
        // 先确认 fast 与 fast->next 都非空，才能安全地走两步
        while (fast && fast->next) {
            slow = slow->next;          // 每轮一步
            fast = fast->next->next;    // 每轮两步
            if (slow == fast) return true;   // 环内相对速度为 1，必定追上
        }
        return false;
    }
};
