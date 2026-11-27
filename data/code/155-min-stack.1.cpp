// 解法一：单栈 + getMin 现场扫描，push/pop/top 为 O(1)，getMin 为 O(n)
class MinStack {
    vector<int> data;

public:
    MinStack() {}

    void push(int val) {
        data.push_back(val);
    }

    void pop() {
        data.pop_back();
    }

    int top() {
        return data.back();
    }

    int getMin() {
        int best = data[0];                  // 题目保证栈非空
        for (int val : data) {
            if (val < best) best = val;
        }
        return best;
    }
};
