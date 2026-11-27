// 解法三：单栈差值法，四个操作均为 O(1)，只用一个栈
class MinStack {
    vector<long long> diff;   // 存 val 减去压入时的最小值
    long long minVal = 0;     // 当前栈中最小值，栈非空时有效

public:
    MinStack() {}

    void push(int val) {
        if (diff.empty()) {
            diff.push_back(0);
            minVal = val;
            return;
        }
        diff.push_back((long long)val - minVal);   // 差值可能超出 int 范围
        if (val < minVal) minVal = val;
    }

    void pop() {
        long long d = diff.back();
        diff.pop_back();
        if (d < 0) minVal -= d;                    // 弹出的是最小值，还原上一层的最小值
    }

    int top() {
        long long d = diff.back();
        return d < 0 ? (int)minVal : (int)(minVal + d);
    }

    int getMin() {
        return (int)minVal;
    }
};
