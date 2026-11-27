// 解法二：递归到链尾再回溯比对，时间 O(n)，空间 O(n)（递归栈）
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        front = head;   // 必须每次重置，否则上一组用例留下的指针会污染结果
        return check(head);
    }
private:
    ListNode* front = nullptr;   // 指向尚未配对的「前半段当前节点」
    bool check(ListNode* node) {
        if (!node) return true;
        // 先递归到链尾，回溯时正好是从后往前取节点
        if (!check(node->next)) return false;
        if (front->val != node->val) return false;
        front = front->next;   // 配对成功，前半段指针后移一格
        return true;
    }
};
