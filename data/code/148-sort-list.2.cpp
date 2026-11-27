// 解法二：自顶向下归并排序，时间 O(n log n)，空间 O(log n)
class Solution {
public:
    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;   // 0 或 1 个节点天然有序
        ListNode* slow = head;
        ListNode* fast = head->next;             // 从 next 起步，保证两节点时左半段非空
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* right = slow->next;
        slow->next = nullptr;                    // 切成两条互不相连的链，否则 merge 会绕回来
        return mergeTwo(sortList(head), sortList(right));
    }

private:
    ListNode* mergeTwo(ListNode* a, ListNode* b) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        while (a && b) {
            if (a->val <= b->val) {
                tail->next = a;
                a = a->next;
            } else {
                tail->next = b;
                b = b->next;
            }
            tail = tail->next;
        }
        tail->next = a ? a : b;   // 剩下那条已有序，整段接上即可
        return dummy.next;
    }
};
