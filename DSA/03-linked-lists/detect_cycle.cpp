
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) : data(value), next(nullptr) {}
};

bool hasCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            return true;
        }
    }

    return false;
}

int main() {
    int n;
    cin >> n;

    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;

        Node* node = new Node(value);

        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    // Position where the tail connects (0-based).
    // -1 means no cycle.
    int pos;
    cin >> pos;

    Node* entry = nullptr;

    if (pos >= 0 && pos < n) {
        entry = head;

        for (int i = 0; i < pos; i++) {
            entry = entry->next;
        }

        tail->next = entry;
    }

    cout << (hasCycle(head) ? "Cycle detected" :
                               "No cycle") << '\n';

    // Break cycle before freeing allocated nodes.
    if (tail != nullptr) {
        tail->next = nullptr;
    }

    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}

