// 解法三：快慢指针 + dummy，一次遍历，时间 O(n)，空间 O(1)
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);
        ListNode* fast = &dummy;
        ListNode* slow = &dummy;
        for (int step = 0; step < n; ++step) fast = fast->next;  // fast 领先 slow 恰好 n 步
        while (fast->next) {                                     // fast 停在尾节点时，slow 停在待删节点前一个
            fast = fast->next;
            slow = slow->next;
        }
        slow->next = slow->next->next;
        return dummy.next;
    }
};
