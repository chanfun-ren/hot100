// 解法三：三次反转，时间 O(n)，空间 O(1)
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = (int)nums.size();
        k %= n;
        reverse(nums.begin(), nums.end());               // 整体倒过来
        reverse(nums.begin(), nums.begin() + k);         // 前 k 个（即原来的末尾 k 个）再倒一次，摆正顺序
        reverse(nums.begin() + k, nums.end());           // 剩下 n-k 个同理
    }
};
