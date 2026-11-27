// 解法三：迭代 + dummy，时间 O(n)，空间 O(1)
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;                      // 已交换部分的尾节点
        while (prev->next && prev->next->next) {
            ListNode* first = prev->next;
            ListNode* second = first->next;
            first->next = second->next;               // 先让 first 绕过 second，避免成环
            second->next = first;
            prev->next = second;                      // 前驱接上新的组头
            prev = first;                             // first 变成这一组的尾巴
        }
        return dummy.next;
    }
};
