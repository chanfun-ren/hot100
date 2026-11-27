// 解法三：迭代 + 虚拟头节点，只改指针，时间 O(m+n)，空间 O(1)
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy(0);   // 哨兵：省掉「结果链表还没有节点」的首节点特判
        ListNode* tail = &dummy;
        while (list1 && list2) {
            // 谁小接谁；相等时接 list1，保证合并是稳定的
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        tail->next = list1 ? list1 : list2;   // 剩余整段已有序，直接挂上
        return dummy.next;
    }
};
