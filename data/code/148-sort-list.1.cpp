// 解法一：转数组排序再重建链表，时间 O(n log n)，空间 O(n)
class Solution {
public:
    ListNode* sortList(ListNode* head) {
        vector<ListNode*> nodes;
        for (ListNode* cur = head; cur; cur = cur->next) {
            nodes.push_back(cur);
        }
        sort(nodes.begin(), nodes.end(), [](ListNode* a, ListNode* b) {
            return a->val < b->val;   // 只比较值，指针位置不重要
        });
        for (int i = 0; i + 1 < (int)nodes.size(); ++i) {
            nodes[i]->next = nodes[i + 1];
        }
        if (nodes.empty()) return nullptr;
        nodes.back()->next = nullptr;   // 新尾巴必须断开，否则残留旧后继成环
        return nodes.front();
    }
};
