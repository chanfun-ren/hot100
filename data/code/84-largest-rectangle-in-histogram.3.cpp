// 解法三：单调栈 + 首尾哨兵，时间 O(n)，空间 O(n)
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        heights.insert(heights.begin(), 0);   // 左哨兵：栈永不为空，宽度公式可直接写 st.back()
        heights.push_back(0);                 // 右哨兵：循环末尾把栈里剩下的柱子全部结算
        int best = 0;
        vector<int> st{0};                    // 存下标，对应高度从栈底到栈顶严格递增；先把左哨兵压进去
        for (int i = 1; i < (int)heights.size(); ++i) {
            while (heights[st.back()] > heights[i]) {
                int h = heights[st.back()];
                st.pop_back();
                best = max(best, h * (i - st.back() - 1));   // 右边界是 i，左边界是新栈顶
            }
            st.push_back(i);
        }
        return best;
    }
};
