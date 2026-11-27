// 解法二：递归，时间 O(n)，空间 O(n)（递归栈）
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        // 空链表或单节点：反转后头还是自己，同时这也是递归的终止条件
        if (!head || !head->next) return head;
        ListNode* newHead = reverseList(head->next);  // 先把后面一整段反转好
        head->next->next = head;   // 此时后继已经变成反转后那段的尾巴，让它指回来
        head->next = nullptr;      // 自己成为新尾巴，next 置空防止成环
        return newHead;
    }
};
