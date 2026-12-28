
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) : data(value), next(nullptr) {}
};

Node* removeNthFromEnd(Node* head, int n) {
    Node dummy(0);
    dummy.next = head;

    Node* fast = &dummy;
    Node* slow = &dummy;

    // Move fast pointer n positions ahead.
    for (int i = 0; i < n; i++) {
        if (fast->next == nullptr) {
            return head;
        }
        fast = fast->next;
    }

    // Move both pointers until fast reaches the last node.
    while (fast->next != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }

    Node* target = slow->next;
    slow->next = target->next;

    delete target;

    return dummy.next;
}

Node* createList(int n) {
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

    return head;
}

void printList(Node* head) {
    while (head != nullptr) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << '\n';
}

int main() {
    int n;
    cin >> n;

    Node* head = createList(n);

    int position;
    cin >> position;

    head = removeNthFromEnd(head, position);

    printList(head);

    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}

