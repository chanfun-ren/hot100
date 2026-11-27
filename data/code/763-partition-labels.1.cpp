// 解法一：不预处理，用 rfind 现查每个字符的最后位置，时间 O(n²)，空间 O(1)
class Solution {
public:
    vector<int> partitionLabels(string s) {
        vector<int> parts;
        int n = (int)s.size();
        int start = 0;
        while (start < n) {
            int end = start;
            // end 会在循环中被撑大，因此必须是「边扫边扩展」而不是先定好范围
            for (int i = start; i <= end; ++i) {
                end = max(end, (int)s.rfind(s[i]));   // rfind 从后往前扫，最坏 O(n)
            }
            parts.push_back(end - start + 1);
            start = end + 1;
        }
        return parts;
    }
};
