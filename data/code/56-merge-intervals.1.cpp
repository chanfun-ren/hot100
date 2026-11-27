// 解法一：不排序，反复两两合并直到稳定，时间最坏 O(n³)，空间 O(n)
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        vector<vector<int>> cur = intervals;
        bool mergedAny = true;
        while (mergedAny) {
            mergedAny = false;
            vector<vector<int>> next;
            vector<bool> absorbed(cur.size(), false);
            for (size_t i = 0; i < cur.size(); ++i) {
                if (absorbed[i]) {
                    continue;
                }
                int lo = cur[i][0];
                int hi = cur[i][1];
                for (size_t j = i + 1; j < cur.size(); ++j) {
                    if (absorbed[j]) {
                        continue;
                    }
                    if (cur[j][0] <= hi && lo <= cur[j][1]) {   // 相交或首尾相接
                        lo = min(lo, cur[j][0]);
                        hi = max(hi, cur[j][1]);
                        absorbed[j] = true;
                        mergedAny = true;
                    }
                }
                next.push_back({lo, hi});
            }
            cur.swap(next);
        }
        sort(cur.begin(), cur.end());        // 输出按左端点升序，与题目示例一致
        return cur;
    }
};
