// 设计题：LeetCode 要求提交 class Trie 本体，本题没有 class Solution 包装
// 解法二：26 叉指针数组 + isEnd，每次操作严格 O(L)
class Trie {
public:
    void insert(const string& word) {
        Trie* node = this;
        for (char c : word) {
            Trie*& child = node->children[c - 'a'];   // 取引用，省掉一次重复下标访问
            if (!child) child = new Trie();
            node = child;
        }
        node->isEnd = true;
    }

    bool search(const string& word) {
        Trie* node = walk(word);
        return node && node->isEnd;   // 走得到还不够，必须是某个单词的结尾
    }

    bool startsWith(const string& prefix) { return walk(prefix) != nullptr; }

private:
    Trie* children[26] = {};   // 值初始化，26 个孩子全部为空
    bool isEnd = false;

    Trie* walk(const string& s) {
        Trie* node = this;
        for (char c : s) {
            node = node->children[c - 'a'];
            if (!node) return nullptr;
        }
        return node;
    }
};
