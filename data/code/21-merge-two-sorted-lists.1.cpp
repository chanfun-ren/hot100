// 解法一：收集所有节点、按值排序后重连，时间 O((m+n)log(m+n))，空间 O(m+n)
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        vector<ListNode*> nodes;
        for (ListNode* p = list1; p; p = p->next) nodes.push_back(p);
        for (ListNode* p = list2; p; p = p->next) nodes.push_back(p);
        if (nodes.empty()) return nullptr;
        sort(nodes.begin(), nodes.end(),
             [](ListNode* x, ListNode* y) { return x->val < y->val; });
        for (size_t i = 0; i + 1 < nodes.size(); ++i) {
            nodes[i]->next = nodes[i + 1];
        }
        nodes.back()->next = nullptr;   // 断掉原链残留的 next，否则可能成环
        return nodes.front();
    }
};
