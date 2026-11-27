// 解法一：哈希集合记录走过的节点，时间 O(n)，空间 O(n)
class Solution {
public:
    bool hasCycle(ListNode *head) {
        unordered_set<ListNode*> visited;
        for (ListNode* node = head; node; node = node->next) {
            // insert 返回 false，说明这个地址之前已经来过，必然成环
            if (!visited.insert(node).second) return true;
        }
        return false;
    }
};
