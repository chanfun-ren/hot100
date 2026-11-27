// 解法二：栈 + 右括号到左括号的映射表，时间 O(n)，空间 O(n)
class Solution {
public:
    bool isValid(string s) {
        unordered_map<char, char> match{{')', '('}, {']', '['}, {'}', '{'}};
        vector<char> stk;
        stk.reserve(s.size());                   // 最坏情况全是左括号
        for (char ch : s) {
            auto it = match.find(ch);
            if (it == match.end()) {             // 左括号：直接压栈
                stk.push_back(ch);
                continue;
            }
            if (stk.empty() || stk.back() != it->second) {
                return false;                    // 没有配对的左括号，或类型不符
            }
            stk.pop_back();
        }
        return stk.empty();                      // 残留的左括号没有被闭合
    }
};
