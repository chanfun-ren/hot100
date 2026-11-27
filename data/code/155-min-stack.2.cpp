// 解法二：同步辅助栈，四个操作均为 O(1)，空间 O(n)
class MinStack {
    stack<int> data;
    stack<int> minData;   // minData 的每一层 = 压入该元素后整个栈的最小值

public:
    MinStack() {}

    void push(int val) {
        data.push(val);
        minData.push(minData.empty() ? val : min(minData.top(), val));
    }

    void pop() {
        data.pop();
        minData.pop();    // 最小值的生命周期和元素相同，必须同步弹出
    }

    int top() {
        return data.top();
    }

    int getMin() {
        return minData.top();
    }
};
