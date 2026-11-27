// 解法三：std::remove 稳定压缩非零元素，再把尾部补 0，时间 O(n)，空间 O(1)
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        auto tail = remove(nums.begin(), nums.end(), 0);  // 非零元素前移，返回新的逻辑结尾
        fill(tail, nums.end(), 0);                        // 尾部残留位置统一写成 0
    }
};
