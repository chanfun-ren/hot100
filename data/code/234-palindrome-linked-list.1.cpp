// 解法一：把值拷进数组后用双指针夹逼，时间 O(n)，空间 O(n)
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        vector<int> values;
        for (ListNode* node = head; node; node = node->next) {
            values.push_back(node->val);
        }
        int left = 0;
        int right = (int)values.size() - 1;
        while (left < right) {
            if (values[left] != values[right]) return false;
            ++left;
            --right;
        }
        return true;
    }
};
