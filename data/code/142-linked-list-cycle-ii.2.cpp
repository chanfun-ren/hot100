// 解法二：快慢指针两阶段（Floyd），时间 O(n)，空间 O(1)
class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {
                // 已证 a = (k-1)L + c：从 head 与相遇点同速走，必在入口重合
                ListNode* entry = head;
                while (entry != slow) {
                    entry = entry->next;
                    slow = slow->next;   // slow 留在相遇点，不能重置
                }
                return entry;
            }
        }
        return nullptr;
    }
};
