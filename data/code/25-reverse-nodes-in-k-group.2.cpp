// 解法二：递归分组，时间 O(n)，空间 O(n/k)（递归栈）
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode* tail = head;                   // tail 最终指向第 k+1 个节点，作为反转区间的开区间右端
        for (int i = 0; i < k; ++i) {
            if (!tail) return head;              // 不足 k 个，这一段原样返回
            tail = tail->next;
        }
        // 反转 [head, tail)：prev 从空开始，所以反转后 head 会成为组尾
        ListNode* prev = nullptr;
        ListNode* cur = head;
        while (cur != tail) {
            ListNode* nextNode = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nextNode;
        }
        // 原 head 已是组尾，接上后面已经处理好的部分；prev 是新组头
        head->next = reverseKGroup(tail, k);
        return prev;
    }
};
