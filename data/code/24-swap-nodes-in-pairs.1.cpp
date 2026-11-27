// 解法一：收集节点指针后按对重连，时间 O(n)，空间 O(n)
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        vector<ListNode*> nodes;
        for (ListNode* node = head; node; node = node->next) nodes.push_back(node);
        for (int i = 0; i + 1 < (int)nodes.size(); i += 2) swap(nodes[i], nodes[i + 1]);
        for (int i = 0; i < (int)nodes.size(); ++i)
            nodes[i]->next = (i + 1 < (int)nodes.size()) ? nodes[i + 1] : nullptr;
        return nodes.empty() ? nullptr : nodes[0];
    }
};
