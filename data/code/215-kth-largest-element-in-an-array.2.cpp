// 解法二：小顶堆维护前 k 大，时间 O(n log k)，空间 O(k)
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> topK;   // 堆顶是这 k 个里最小的
        for (int x : nums) {
            topK.push(x);
            if ((int)topK.size() > k) topK.pop();   // 先进后出，堆才不会被弹空
        }
        return topK.top();
    }
};
