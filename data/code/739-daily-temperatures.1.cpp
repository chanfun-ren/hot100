// 解法一：暴力双重循环，时间 O(n²)，空间 O(1)（答案数组不计）
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = (int)temperatures.size();
        vector<int> answer(n, 0);
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (temperatures[j] > temperatures[i]) {
                    answer[i] = j - i;   // 第一个更暖的日子，填完就没必要继续往后找
                    break;
                }
            }
        }
        return answer;
    }
};
