
#include <iostream>
#include <unordered_map>
using namespace std;

class LRUCache {
private:
    struct Node {
        int key, value;
        Node* prev;
        Node* next;

        Node(int k, int v)
            : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;

    Node* head;
    Node* tail;

    unordered_map<int, Node*> cache;

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertAtFront(Node* node) {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        insertAtFront(node);
    }

    void evictLRU() {
        Node* lru = tail->prev;

        removeNode(lru);
        cache.erase(lru->key);

        delete lru;
    }

public:
    LRUCache(int cap) : capacity(cap) {
        head = new Node(-1, -1);
        tail = new Node(-1, -1);

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        auto it = cache.find(key);

        if (it == cache.end()) {
            return -1;
        }

        Node* node = it->second;
        moveToFront(node);

        return node->value;
    }

    void put(int key, int value) {
        if (capacity <= 0) {
            return;
        }

        auto it = cache.find(key);

        if (it != cache.end()) {
            Node* node = it->second;
            node->value = value;
            moveToFront(node);
            return;
        }

        if (cache.size() == capacity) {
            evictLRU();
        }

        Node* node = new Node(key, value);

        insertAtFront(node);
        cache[key] = node;
    }

    ~LRUCache() {
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;
};

int main() {
    int capacity, q;
    cin >> capacity >> q;

    LRUCache cache(capacity);

    while (q--) {
        string operation;
        cin >> operation;

        if (operation == "PUT") {
            int key, value;
            cin >> key >> value;

            cache.put(key, value);
        }
        else if (operation == "GET") {
            int key;
            cin >> key;

            cout << cache.get(key) << '\n';
        }
    }

    return 0;
}

