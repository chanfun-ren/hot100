// 解法一：把 A 的节点全部塞进哈希集合，再让 B 顺着走，时间 O(m+n)，空间 O(m)
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        unordered_set<ListNode*> seen;
        for (ListNode* node = headA; node; node = node->next) {
            seen.insert(node);
        }
        // B 从自己的头开始走，第一次撞上 A 的节点处就是交点
        for (ListNode* node = headB; node; node = node->next) {
            if (seen.count(node)) return node;
        }
        return nullptr;
    }
};
