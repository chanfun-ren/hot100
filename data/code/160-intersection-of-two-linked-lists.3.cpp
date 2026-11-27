// 解法三：双指针互换起点，时间 O(m+n)，空间 O(1)
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        ListNode *p = headA;
        ListNode *q = headB;
        // p 走完 A 就换到 B 的头部，q 走完 B 就换到 A 的头部。
        // 这样两人走的总路程都是 m+n，交点处必然相遇；无交点时同时变空。
        while (p != q) {
            p = p ? p->next : headB;
            q = q ? q->next : headA;
        }
        return p;
    }
};
