// 解法二：26 个字母的计数作为分组键，时间 O(n·k)，空间 O(n·k)
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        for (const string& s : strs) {
            string key(26, char(0));            // 每个字节存一个字母的计数
            for (char c : s) {
                ++key[c - 'a'];                 // 串长 <= 100，单字节存得下
            }
            groups[key].push_back(s);
        }

        vector<vector<string>> ans;
        ans.reserve(groups.size());
        for (auto& [key, group] : groups) {
            ans.push_back(move(group));
        }
        return ans;
    }
};
