// 解法二：先量长度再对齐，时间 O(m+n)，空间 O(1)
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        int lenA = length(headA);
        int lenB = length(headB);
        ListNode *p = headA;
        ListNode *q = headB;
        // 让长的那条先单独走掉长度差，之后两指针到交点的距离才相等
        while (lenA > lenB) { p = p->next; --lenA; }
        while (lenB > lenA) { q = q->next; --lenB; }
        // 无交点时两指针会在同一轮里一起变成空，循环照样正常结束
        while (p != q) {
            p = p->next;
            q = q->next;
        }
        return p;
    }
private:
    int length(ListNode* head) {
        int count = 0;
        for (ListNode* node = head; node; node = node->next) ++count;
        return count;
    }
};
