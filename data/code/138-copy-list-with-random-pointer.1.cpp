// 解法一：先复制 next 链，再按 random 的下标补指针，时间 O(n²)，空间 O(1)（不计结果）
class Solution {
public:
    Node* copyRandomList(Node* head) {
        Node dummy(0);
        Node* tail = &dummy;
        // 第一遍只复制 next 链，random 稍后再说
        for (Node* cur = head; cur; cur = cur->next) {
            tail->next = new Node(cur->val);
            tail = tail->next;
        }
        // 第二遍：random 指向原链第几个节点，副本就走到第几个节点
        Node* copy = dummy.next;
        for (Node* cur = head; cur; cur = cur->next, copy = copy->next) {
            copy->random = nullptr;
            if (!cur->random) continue;
            int steps = 0;
            for (Node* p = head; p != cur->random; p = p->next) ++steps;
            Node* target = dummy.next;
            while (steps-- > 0) target = target->next;
            copy->random = target;
        }
        return dummy.next;
    }
};
