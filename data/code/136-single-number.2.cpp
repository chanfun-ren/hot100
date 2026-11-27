// 解法二：哈希集合成对抵消，时间 O(n)，空间 O(n)
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        unordered_set<int> unpaired;
        for (int value : nums) {
            if (unpaired.count(value)) {
                unpaired.erase(value);      // 第二次见到，两个一起消掉
            } else {
                unpaired.insert(value);
            }
        }
        return *unpaired.begin();           // 抵消完只剩落单的那个
    }
};
