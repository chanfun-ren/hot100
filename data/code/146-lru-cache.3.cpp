// 解法三：哈希表 + std::list::splice，get / put 均摊 O(1)
class LRUCache {
public:
    LRUCache(int capacity) : cap_(capacity) {}

    int get(int key) {
        auto it = index_.find(key);
        if (it == index_.end()) return -1;
        // splice 只改指针、不搬元素，迭代器保持有效；本来就在头部时是空操作
        items_.splice(items_.begin(), items_, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = index_.find(key);
        if (it != index_.end()) {
            it->second->second = value;
            items_.splice(items_.begin(), items_, it->second);
            return;
        }
        if ((int)index_.size() == cap_) {
            index_.erase(items_.back().first);   // 先按 key 删索引，再弹链表
            items_.pop_back();
        }
        items_.emplace_front(key, value);
        index_[key] = items_.begin();
    }

private:
    int cap_;
    list<pair<int, int>> items_;    // 头部最新，尾部最旧
    unordered_map<int, list<pair<int, int>>::iterator> index_;
};
