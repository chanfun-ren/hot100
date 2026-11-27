// 解法二：哈希表 + 手写双向链表（哨兵头尾），get / put 均摊 O(1)
class LRUCache {
public:
    LRUCache(int capacity) : cap_(capacity) {
        head_ = new Node{0, 0, nullptr, nullptr};   // 哨兵：head_->next 是最新节点
        tail_ = new Node{0, 0, nullptr, nullptr};   // 哨兵：tail_->prev 是最旧节点
        head_->next = tail_;
        tail_->prev = head_;
    }

    ~LRUCache() {
        while (head_) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
    }

    int get(int key) {
        auto it = index_.find(key);
        if (it == index_.end()) return -1;
        moveToFront(it->second);             // 读也算使用，命中就提到头部
        return it->second->value;
    }

    void put(int key, int value) {
        auto it = index_.find(key);
        if (it != index_.end()) {
            it->second->value = value;       // 已有 key：改值 + 提头部
            moveToFront(it->second);
            return;
        }
        if ((int)index_.size() == cap_) {
            Node* victim = tail_->prev;      // 最久未使用的一定在尾部
            unlink(victim);
            index_.erase(victim->key);
            delete victim;                   // 两个结构必须同时删干净
        }
        Node* node = new Node{key, value, nullptr, nullptr};
        linkFront(node);
        index_[key] = node;
    }

private:
    struct Node {
        int key;
        int value;
        Node* prev;
        Node* next;
    };

    void unlink(Node* node) {
        node->prev->next = node->next;       // 两个方向都要改
        node->next->prev = node->prev;
    }

    void linkFront(Node* node) {
        node->prev = head_;
        node->next = head_->next;
        head_->next->prev = node;
        head_->next = node;
    }

    void moveToFront(Node* node) {
        if (head_->next == node) return;     // 已在头部，省掉四次指针赋值
        unlink(node);
        linkFront(node);
    }

    int cap_;
    Node* head_;
    Node* tail_;
    unordered_map<int, Node*> index_;        // key -> 链表节点
};
