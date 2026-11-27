// 解法一：反复删除相邻的匹配括号对，时间 O(n²)，空间 O(1)
class Solution {
public:
    bool isValid(string s) {
        const string pairs[3] = {"()", "[]", "{}"};
        bool erased = true;
        while (erased) {
            erased = false;
            for (const string& p : pairs) {
                size_t pos = s.find(p);          // 最内层的一对必然相邻
                if (pos != string::npos) {
                    s.erase(pos, 2);
                    erased = true;
                    break;                       // 每轮只删一对，重新从头找
                }
            }
        }
        return s.empty();
    }
};
