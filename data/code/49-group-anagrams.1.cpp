// 解法一：把每个串排序后作为分组键，时间 O(n·k log k)，空间 O(n·k)
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        for (const string& s : strs) {
            string key = s;
            sort(key.begin(), key.end());       // 异位词排序后得到同一个串
            groups[key].push_back(s);
        }

        vector<vector<string>> ans;
        ans.reserve(groups.size());
        for (auto& [key, group] : groups) {
            ans.push_back(move(group));         // 整组搬走，避免逐个字符串拷贝
        }
        return ans;
    }
};
