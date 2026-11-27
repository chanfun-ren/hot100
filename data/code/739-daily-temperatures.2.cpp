// 解法二：单调栈，时间 O(n)，空间 O(n)
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = (int)temperatures.size();
        vector<int> answer(n, 0);
        vector<int> pending;   // 存下标，对应温度从栈底到栈顶严格递减
        for (int i = 0; i < n; ++i) {
            while (!pending.empty() && temperatures[i] > temperatures[pending.back()]) {
                int day = pending.back();
                pending.pop_back();
                answer[day] = i - day;   // 出栈即结算，且只会结算这一次
            }
            pending.push_back(i);        // 当天也要继续等一个更暖的日子
        }
        return answer;
    }
};
