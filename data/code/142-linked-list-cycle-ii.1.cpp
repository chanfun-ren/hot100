// 解法一：哈希集合，第一个重复出现的节点就是入环点，时间 O(n)，空间 O(n)
class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        unordered_set<ListNode*> visited;
        for (ListNode* node = head; node; node = node->next) {
            // 第二次到访的节点，正是环的入口
            if (!visited.insert(node).second) return node;
        }
        return nullptr;
    }
};
