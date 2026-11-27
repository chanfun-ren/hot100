// 解法三：自底向上归并，时间 O(n log n)，空间 O(1)
class Solution {
public:
    ListNode* sortList(ListNode* head) {
        int n = 0;
        for (ListNode* cur = head; cur; cur = cur->next) ++n;
        ListNode dummy(0);
        dummy.next = head;
        for (int step = 1; step < n; step <<= 1) {   // 段长 1,2,4,8 逐层翻倍
            ListNode* prev = &dummy;                 // 每轮重新从哑头开始串
            ListNode* cur = dummy.next;
            while (cur) {
                ListNode* left = cur;
                ListNode* right = split(left, step);  // 截下长 step 的左段，right 是右段起点
                cur = split(right, step);             // 截下右段，cur 留给下一组
                prev = mergeTwo(left, right, prev);   // 合并结果接到 prev 后面，返回新链尾
            }
        }
        return dummy.next;
    }

private:
    // 从 head 起数 step 个节点并断开，返回第 step + 1 个节点（不足则返回空）
    ListNode* split(ListNode* head, int step) {
        for (int i = 1; head && i < step; ++i) head = head->next;
        if (!head) return nullptr;
        ListNode* rest = head->next;
        head->next = nullptr;
        return rest;
    }

    // 把两条有序链按序接到 prev 之后，返回合并后的尾节点
    ListNode* mergeTwo(ListNode* a, ListNode* b, ListNode* prev) {
        ListNode* tail = prev;
        while (a && b) {
            if (a->val <= b->val) {
                tail->next = a;
                a = a->next;
            } else {
                tail->next = b;
                b = b->next;
            }
            tail = tail->next;
        }
        tail->next = a ? a : b;
        while (tail->next) tail = tail->next;   // 走到真正的尾巴，交给下一组继续接
        return tail;
    }
};
