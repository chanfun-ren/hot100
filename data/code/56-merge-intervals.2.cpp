// 解法二：扫描线，把区间拆成端点事件，时间 O(n log n)，空间 O(n)
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // first 是坐标，second 是事件类型：0 表示起点，1 表示终点
        vector<pair<int, int>> events;
        events.reserve(intervals.size() * 2);
        for (auto& seg : intervals) {
            events.push_back({seg[0], 0});
            events.push_back({seg[1], 1});
        }
        // 同一坐标上起点排在终点之前，否则 [1,2] 与 [2,3] 会在坐标 2 处被切断
        sort(events.begin(), events.end());

        vector<vector<int>> merged;
        int depth = 0;                       // 当前位置被多少个区间覆盖
        int start = 0;
        for (auto& ev : events) {
            if (ev.second == 0) {
                if (depth == 0) {
                    start = ev.first;        // 覆盖层数由 0 变正，一段合并区间开始
                }
                ++depth;
            } else {
                --depth;
                if (depth == 0) {
                    merged.push_back({start, ev.first});
                }
            }
        }
        return merged;
    }
};
