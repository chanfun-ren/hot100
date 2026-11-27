// 解法二：递归，时间 O(n)，空间 O(n)（递归栈）
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        if (!head || !head->next) return head;        // 0 个或 1 个节点，无需交换
        ListNode* second = head->next;
        head->next = swapPairs(second->next);         // 先把后面各组换好，接在 head 后面
        second->next = head;
        return second;
    }
};
