// 解法二：预处理最后出现位置 + 一次扫描，时间 O(n)，空间 O(1)（26 个字母）
class Solution {
public:
    vector<int> partitionLabels(string s) {
        int last[26] = {0};
        for (int i = 0; i < (int)s.size(); ++i) {
            last[s[i] - 'a'] = i;
        }
        vector<int> parts;
        int start = 0, end = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            end = max(end, last[s[i] - 'a']);  // 块内任何字符的最后出现位置都在块内
            if (i == end) {                    // 块已闭合，此刻必须切
                parts.push_back(end - start + 1);
                start = i + 1;
            }
        }
        return parts;
    }
};
