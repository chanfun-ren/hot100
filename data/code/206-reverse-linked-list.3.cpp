// 解法三：迭代三指针，时间 O(n)，空间 O(1)
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;   // 已经反转好的那段的头
        while (head) {
            ListNode* nextNode = head->next;  // 先存后继，改完指针就找不到了
            head->next = prev;
            prev = head;
            head = nextNode;
        }
        return prev;
    }
};
