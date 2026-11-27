// 解法三：最小堆每轮取堆顶，时间 O(N log k)，空间 O(k)
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // priority_queue 默认大顶堆，比较器写成 > 才是小顶堆
        auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> heap(cmp);
        for (ListNode* head : lists) {
            if (head) heap.push(head);   // 空链表不能入堆，否则会解引用空指针
        }
        ListNode dummy(0);
        ListNode* tail = &dummy;
        while (!heap.empty()) {
            ListNode* node = heap.top();
            heap.pop();
            tail->next = node;          // 复用一个原节点
            tail = node;
            if (node->next) heap.push(node->next);   // 同一条链的下一个候选入堆
        }
        return dummy.next;
    }
};
