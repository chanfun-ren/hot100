// 解法二：迭代倍增，每加一个元素就把已有子集各复制一份并追加它，时间 O(n × 2ⁿ)，空间 O(1)（不计结果）
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> result{{}};       // 空集是「还没考虑任何元素」时唯一的子集
        for (int x : nums) {
            int base = (int)result.size();    // 先锁定旧子集数量，本轮新增的不再参与复制
            for (int i = 0; i < base; ++i) {
                result.push_back(result[i]);  // 复制旧子集，再把它变成「含 x」的那一份
                result.back().push_back(x);
            }
        }
        return result;
    }
};
