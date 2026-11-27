// 解法三：原地交织复制，时间 O(n)，空间 O(1)
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        // 第一步：把副本插到原节点后面，形成 old -> copy -> old_next
        for (Node* cur = head; cur; cur = cur->next->next) {
            Node* copy = new Node(cur->val);
            copy->next = cur->next;
            cur->next = copy;
        }
        // 第二步：副本的 random = 原节点 random 的副本（即 random->next）
        for (Node* cur = head; cur; cur = cur->next->next) {
            if (cur->random) cur->next->random = cur->random->next;
        }
        // 第三步：把交织的两条链拆开，副本的 next 指向下一个副本
        Node* copyHead = head->next;
        for (Node* cur = head; cur; cur = cur->next) {
            Node* copy = cur->next;
            Node* nextOrigin = copy->next;
            cur->next = nextOrigin;                    // 还原原链
            copy->next = nextOrigin ? nextOrigin->next : nullptr;
        }
        return copyHead;
    }
};
