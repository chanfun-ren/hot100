// 解法二：按高度从高到低激活柱子，并查集维护连续段长度，时间 O(n log n)，空间 O(n)
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = (int)heights.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return heights[a] > heights[b]; });

        vector<int> parent(n), segLen(n, 0);
        iota(parent.begin(), parent.end(), 0);
        vector<char> active(n, 0);
        int longest = 0, best = 0;

        for (int i = 0; i < n;) {
            int h = heights[order[i]];
            int j = i;
            // 同一高度必须整组激活完再结算，否则会漏掉同样高的相邻柱子
            while (j < n && heights[order[j]] == h) {
                int pos = order[j++];
                active[pos] = 1;
                segLen[pos] = 1;
                if (pos > 0 && active[pos - 1]) merge(parent, segLen, pos, pos - 1);
                if (pos + 1 < n && active[pos + 1]) merge(parent, segLen, pos, pos + 1);
                longest = max(longest, segLen[find(parent, pos)]);
            }
            // 此时所有高度 >= h 的柱子都已激活，longest 就是高度 h 能撑起的最大宽度
            best = max(best, h * longest);
            i = j;
        }
        return best;
    }

private:
    int find(vector<int>& parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];   // 路径减半
            x = parent[x];
        }
        return x;
    }

    void merge(vector<int>& parent, vector<int>& segLen, int a, int b) {
        int ra = find(parent, a), rb = find(parent, b);
        if (ra == rb) return;
        parent[rb] = ra;
        segLen[ra] += segLen[rb];
    }
};
