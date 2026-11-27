// 解法三：双栈迭代，时间 O(L×d)，空间 O(d + L)
class Solution {
public:
    string decodeString(string s) {
        stack<int> repeatStack;      // 每一层括号的重复次数
        stack<string> prefixStack;   // 每一层括号之前已经拼好的前缀
        string cur;                  // 正在构造的这一层
        int repeat = 0;
        for (char ch : s) {
            if (ch >= '0' && ch <= '9') {
                repeat = repeat * 10 + (ch - '0');    // 倍数可能有多位
            } else if (ch == '[') {
                repeatStack.push(repeat);
                prefixStack.push(cur);                // 保存现场后重置，开始新的一层
                repeat = 0;
                cur.clear();
            } else if (ch == ']') {
                int times = repeatStack.top();
                repeatStack.pop();
                string expanded;
                for (int i = 0; i < times; ++i) {
                    expanded += cur;
                }
                cur = prefixStack.top();              // 先取回前缀，再把展开结果接上去
                prefixStack.pop();
                cur += expanded;
            } else {
                cur += ch;
            }
        }
        return cur;
    }
};
