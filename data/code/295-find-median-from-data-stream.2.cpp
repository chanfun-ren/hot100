// 解法二：保持有序数组，二分找位置再插入，addNum 时间 O(n)，findMedian 时间 O(1)
class MedianFinder {
    vector<int> sorted;
public:
    void addNum(int num) {
        // lower_bound 是 O(log n)，真正的代价在 insert 搬移后面的元素，仍是 O(n)
        sorted.insert(lower_bound(sorted.begin(), sorted.end(), num), num);
    }

    double findMedian() {
        int n = (int)sorted.size();
        if (n % 2 == 1) return sorted[n / 2];
        return (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;
    }
};
