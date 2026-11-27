// 解法一：两趟扫描，先求长度再定位前驱，时间 O(n)，空间 O(1)
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int length = 0;
        for (ListNode* node = head; node; node = node->next) ++length;
        ListNode dummy(0, head);
        ListNode* prev = &dummy;                       // 待删节点的前驱，dummy 保证它一定存在
        for (int step = 0; step < length - n; ++step) prev = prev->next;
        prev->next = prev->next->next;
        return dummy.next;
    }
};
