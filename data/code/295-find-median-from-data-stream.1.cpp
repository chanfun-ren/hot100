// 解法一：追加后每次查询拷贝排序，addNum 时间 O(1)，findMedian 时间 O(n log n)
class MedianFinder {
    vector<int> data;
public:
    void addNum(int num) {
        data.push_back(num);
    }

    double findMedian() {
        vector<int> sorted = data;
        sort(sorted.begin(), sorted.end());
        int n = (int)sorted.size();
        if (n % 2 == 1) return sorted[n / 2];
        return (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;
    }
};
