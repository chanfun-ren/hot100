// 解法二：栈 + 哨兵，时间 O(n)，空间 O(n)
class Solution {
public:
    int longestValidParentheses(string s) {
        stack<int> st;
        st.push(-1);                     // 哨兵：栈底永远是「最近一个没被匹配的下标」
        int best = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            if (s[i] == '(') {
                st.push(i);
            } else {
                st.pop();
                if (st.empty()) {
                    st.push(i);          // 这个右括号多余，它成为新的分界点
                } else {
                    best = max(best, i - st.top());
                }
            }
        }
        return best;
    }
};
