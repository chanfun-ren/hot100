// 解法一：先把节点指针按顺序存进数组，再倒着改 next，时间 O(n)，空间 O(n)
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        vector<ListNode*> nodes;
        for (ListNode* node = head; node; node = node->next) {
            nodes.push_back(node);
        }
        // 从后往前，每个节点的 next 指向它在数组里的前一个节点
        for (int i = (int)nodes.size() - 1; i > 0; --i) {
            nodes[i]->next = nodes[i - 1];
        }
        // 原来的头节点变成新尾巴，必须显式断开，否则会成环
        if (!nodes.empty()) nodes[0]->next = nullptr;
        return nodes.empty() ? nullptr : nodes.back();
    }
};
