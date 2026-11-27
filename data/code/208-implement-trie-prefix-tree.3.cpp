// 设计题：LeetCode 要求提交 class Trie 本体，本题没有 class Solution 包装
// 解法三：unordered_map 存孩子，空间只跟真实边数有关
class Trie {
public:
    void insert(const string& word) {
        Trie* node = this;
        for (char c : word) {
            Trie*& child = node->children[c];   // 不存在的字符会被默认插入 nullptr
            if (!child) child = new Trie();
            node = child;
        }
        node->isEnd = true;
    }

    bool search(const string& word) {
        const Trie* node = walk(word);
        return node && node->isEnd;
    }

    bool startsWith(const string& prefix) { return walk(prefix) != nullptr; }

private:
    unordered_map<char, Trie*> children;
    bool isEnd = false;

    // const 对象上不能用 operator[]（它会插入条目），所以这里必须用 find
    const Trie* walk(const string& s) const {
        const Trie* node = this;
        for (char c : s) {
            auto it = node->children.find(c);
            if (it == node->children.end()) return nullptr;
            node = it->second;
        }
        return node;
    }
};
