// 解法一：反复展开最内层括号，时间 O(n² + 输出长度)，空间 O(输出长度)
class Solution {
public:
    string decodeString(string s) {
        while (true) {
            size_t close = s.find(']');
            if (close == string::npos) break;
            size_t open = s.rfind('[', close);            // 第一个右括号左边最近的左括号即最内层
            size_t start = open;
            while (start > 0 && s[start - 1] >= '0' && s[start - 1] <= '9') {
                --start;                                  // 倍数可能是多位数字
            }
            int repeat = stoi(s.substr(start, open - start));
            string inner = s.substr(open + 1, close - open - 1);
            string expanded;
            expanded.reserve(inner.size() * repeat);
            for (int i = 0; i < repeat; ++i) {
                expanded += inner;
            }
            s.replace(start, close - start + 1, expanded);  // 连倍数带括号一起替换
        }
        return s;
    }
};
