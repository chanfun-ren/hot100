// 解法一：每 k 个节点压栈再弹出，时间 O(n)，空间 O(k)
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy(0);
        dummy.next = nullptr;
        ListNode* tail = &dummy;                 // 已处理部分的尾巴，新节点都往它后面挂
        ListNode* cur = head;                    // 当前这一组的第一个节点
        while (cur) {
            stack<ListNode*> bucket;
            ListNode* probe = cur;
            for (int i = 0; i < k && probe; ++i) {
                bucket.push(probe);
                probe = probe->next;
            }
            if ((int)bucket.size() < k) {        // 凑不满 k 个，尾巴原样保留
                tail->next = cur;
                return dummy.next;
            }
            while (!bucket.empty()) {            // 弹栈顺序就是逆序
                tail->next = bucket.top();
                bucket.pop();
                tail = tail->next;
            }
            cur = probe;                         // probe 停在下一组的第一个节点
        }
        tail->next = nullptr;                    // 最后一组翻转后，原组头的 next 还是脏的，必须断开
        return dummy.next;
    }
};
