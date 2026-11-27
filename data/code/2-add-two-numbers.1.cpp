// 解法一：递归逐位相加，时间 O(max(m,n))，空间 O(max(m,n))（递归栈）
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        return add(l1, l2, 0);
    }
private:
    ListNode* add(ListNode* a, ListNode* b, int carry) {
        if (!a && !b && carry == 0) return nullptr;   // 三样都空才是真正的结束
        int sum = carry + (a ? a->val : 0) + (b ? b->val : 0);
        // 先建当前位，再把进位交给下一层，和手写竖式完全一致
        ListNode* node = new ListNode(sum % 10);
        node->next = add(a ? a->next : nullptr, b ? b->next : nullptr, sum / 10);
        return node;
    }
};
