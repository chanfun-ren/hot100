// 解法一：顺序两两合并，时间 O(N·k)，空间 O(1)（不计结果）
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        ListNode* merged = nullptr;
        for (ListNode* head : lists) {
            merged = merge(merged, head);
        }
        return merged;
    }
private:
    ListNode* merge(ListNode* a, ListNode* b) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        while (a && b) {
            if (a->val <= b->val) { tail->next = a; a = a->next; }
            else { tail->next = b; b = b->next; }
            tail = tail->next;
        }
        tail->next = a ? a : b;   // 剩余整段直接挂上
        return dummy.next;
    }
};
