// 解法三：迭代 + dummy 就地反转，时间 O(n)，空间 O(1)
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy(0);
        dummy.next = head;                       // dummy 让第一组也有前驱，省掉头节点特判
        ListNode* groupPrev = &dummy;            // 上一组的尾巴，也是本组的前驱
        while (true) {
            ListNode* kth = groupPrev;
            for (int i = 0; i < k && kth; ++i) {
                kth = kth->next;
            }
            if (!kth) break;                     // 剩余不足 k 个，整段保持原样
            ListNode* groupNext = kth->next;
            // prev 从 groupNext 起步：反转结束时组尾已经接好后继，少一次赋值
            ListNode* prev = groupNext;
            ListNode* cur = groupPrev->next;
            while (cur != groupNext) {
                ListNode* nextNode = cur->next;
                cur->next = prev;
                prev = cur;
                cur = nextNode;
            }
            ListNode* groupHead = kth;            // 反转后 kth 变成组头
            ListNode* groupTail = groupPrev->next; // 原组头变成组尾（它的 next 已被改写，但前驱指向没变）
            groupPrev->next = groupHead;
            groupPrev = groupTail;                // 前移到下一组的前驱
        }
        return dummy.next;
    }
};
