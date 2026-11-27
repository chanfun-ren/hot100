// 设计题：LeetCode 要求提交 class Trie 本体，本题没有 class Solution 包装
// 解法一：两个哈希集合，分别存完整单词和它的全部前缀
class Trie {
public:
    void insert(const string& word) {
        words.insert(word);
        for (int len = 1; len <= (int)word.size(); ++len) {
            prefixes.insert(word.substr(0, len));   // 每插一个词就多存 L 个前缀串
        }
    }

    bool search(const string& word) { return words.count(word) > 0; }

    bool startsWith(const string& prefix) { return prefixes.count(prefix) > 0; }

private:
    unordered_set<string> words;
    unordered_set<string> prefixes;
};
