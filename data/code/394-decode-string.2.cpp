// 解法二：递归下降，时间 O(L×d)，空间 O(d + L)
class Solution {
public:
    string decodeString(string s) {
        int pos = 0;
        return parse(s, pos);
    }

private:
    // 解析到匹配的右括号或串尾为止，返回本层展开结果；pos 停在右括号上，由上层跳过
    string parse(const string& s, int& pos) {
        string res;
        int repeat = 0;
        while (pos < (int)s.size()) {
            char ch = s[pos];
            if (ch >= '0' && ch <= '9') {
                repeat = repeat * 10 + (ch - '0');    // 逐位读出完整倍数
                ++pos;
            } else if (ch == '[') {
                ++pos;                                // 跳过左括号，进入下一层
                string inner = parse(s, pos);
                for (int i = 0; i < repeat; ++i) {
                    res += inner;
                }
                repeat = 0;
                ++pos;                                // 跳过与它匹配的右括号
            } else if (ch == ']') {
                return res;                           // 交给上层去乘倍数
            } else {
                res += ch;
                ++pos;
            }
        }
        return res;
    }
};
