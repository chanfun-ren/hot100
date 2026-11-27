// 解法三：快慢指针找中点 + 原地反转后半段，时间 O(n)，空间 O(1)
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        if (!head || !head->next) return true;
        // 快指针一次两步，让 slow 停在「前半段的最后一个节点」
        ListNode *slow = head, *fast = head;
        while (fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* secondHalf = reverse(slow->next);
        bool palindrome = true;
        ListNode *front = head, *back = secondHalf;
        while (back) {   // 后半段长度不超过前半段，走完它就是比完了
            if (front->val != back->val) {
                palindrome = false;
                break;
            }
            front = front->next;
            back = back->next;
        }
        slow->next = reverse(secondHalf);   // 还原链表，不破坏调用方的数据
        return palindrome;
    }
private:
    ListNode* reverse(ListNode* head) {
        ListNode* prev = nullptr;
        while (head) {
            ListNode* nextNode = head->next;
            head->next = prev;
            prev = head;
            head = nextNode;
        }
        return prev;
    }
};
