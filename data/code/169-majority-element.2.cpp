// 解法二：哈希表计数，时间 O(n)，空间 O(n)
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        unordered_map<int, int> freq;
        int half = (int)nums.size() / 2;
        for (int value : nums) {
            if (++freq[value] > half) {     // 计数突破半数线就可以提前返回
                return value;
            }
        }
        return -1;                          // 题目保证有解，这行不会被执行
    }
};
