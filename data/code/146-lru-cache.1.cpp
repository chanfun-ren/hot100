// 解法一：哈希表 + 访问时间戳，get O(1)，put 淘汰时 O(n)
class LRUCache {
public:
    LRUCache(int capacity) : cap_(capacity) {}

    int get(int key) {
        auto it = cache_.find(key);
        if (it == cache_.end()) return -1;
        it->second.stamp = ++clock_;   // 命中即刷新「最近使用」
        return it->second.value;
    }

    void put(int key, int value) {
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            it->second.value = value;
            it->second.stamp = ++clock_;
            return;
        }
        if ((int)cache_.size() == cap_) {
            auto victim = cache_.begin();   // 线性扫出时间戳最小的条目
            for (auto cur = cache_.begin(); cur != cache_.end(); ++cur) {
                if (cur->second.stamp < victim->second.stamp) victim = cur;
            }
            cache_.erase(victim);
        }
        cache_[key] = Entry{value, ++clock_};
    }

private:
    struct Entry {
        int value;
        long long stamp;
    };
    int cap_;
    long long clock_ = 0;                // 单调递增的访问序号，用 long long 防溢出
    unordered_map<int, Entry> cache_;    // key -> (值, 最近访问序号)
};
