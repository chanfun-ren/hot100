// 解法二：环状接力，每个位置直接落到终点，时间 O(n)，空间 O(1)
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = (int)nums.size();
        k %= n;
        int moved = 0;                       // 一共只有 n 个位置要填，数满就停
        for (int start = 0; moved < n; ++start) {
            int current = start;
            int carried = nums[start];       // 手里拿着的这个数还没放到正确位置
            do {
                int target = (current + k) % n;
                swap(carried, nums[target]); // 放下手里的，把原主接过来继续传
                current = target;
                ++moved;
            } while (current != start);      // 回到起点说明这个环走完
        }
    }
};
