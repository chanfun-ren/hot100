// 解法三：大顶堆存较小一半 + 小顶堆存较大一半，addNum 时间 O(log n)，findMedian 时间 O(1)
class MedianFinder {
    priority_queue<int> low;                              // 较小的一半，堆顶是这半边的最大值
    priority_queue<int, vector<int>, greater<int>> high;  // 较大的一半，堆顶是这半边的最小值
public:
    void addNum(int num) {
        low.push(num);          // 先无脑塞进小的一半
        high.push(low.top());   // 再把 low 的最大值倒给 high，保证 low 里所有数都不大于 high 里的
        low.pop();
        if (high.size() > low.size()) {   // 维持 low.size() 等于 high.size() 或比它多 1
            low.push(high.top());
            high.pop();
        }
    }

    double findMedian() {
        if (low.size() > high.size()) return low.top();
        return (low.top() + high.top()) / 2.0;
    }
};
