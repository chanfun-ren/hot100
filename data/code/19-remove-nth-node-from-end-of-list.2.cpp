// 解法二：递归回溯，倒数第几个在回溯时自然可知，时间 O(n)，空间 O(n)（递归栈）
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int position = 0;                              // 回溯时累计：当前节点是倒数第几个
        return removeFromEnd(head, n, position);
    }
private:
    ListNode* removeFromEnd(ListNode* node, int n, int& position) {
        if (!node) return nullptr;
        node->next = removeFromEnd(node->next, n, position);  // 先把后缀处理完，再决定自己留不留
        ++position;
        return position == n ? node->next : node;             // 返回后继即从链上摘掉自己
    }
};
