// 解法二：哈希表两遍，时间 O(n)，空间 O(n)
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        unordered_map<Node*, Node*> copied;   // 原节点地址 -> 副本地址
        // 第一遍只建节点，保证连 random 时目标一定已经存在
        for (Node* cur = head; cur; cur = cur->next) {
            copied[cur] = new Node(cur->val);
        }
        // 第二遍用映射把 next 和 random 一次性接好，空指针单独处理
        for (Node* cur = head; cur; cur = cur->next) {
            copied[cur]->next = cur->next ? copied[cur->next] : nullptr;
            copied[cur]->random = cur->random ? copied[cur->random] : nullptr;
        }
        return copied[head];
    }
};
