// 解法三：按左端点排序后一次扫描，时间 O(n log n)，空间 O(log n)
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());   // pair 式比较，先比左端点
        vector<vector<int>> merged;
        for (auto& seg : intervals) {
            // 左端点没越过上一段的右端点，说明接得上，直接延长上一段
            if (!merged.empty() && seg[0] <= merged.back()[1]) {
                merged.back()[1] = max(merged.back()[1], seg[1]);
            } else {
                merged.push_back(seg);
            }
        }
        return merged;
    }
};
