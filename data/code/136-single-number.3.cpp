// 解法三：按位异或，时间 O(n)，空间 O(1)
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int result = 0;                     // 0 是异或的单位元
        for (int value : nums) {
            result ^= value;                // a ^ a = 0，成对的元素自己抵消掉
        }
        return result;
    }
};
