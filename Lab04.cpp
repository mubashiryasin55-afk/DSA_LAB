#include <iostream>
using namespace std;

struct Node { int data; Node *next, *prev; Node(int x): data(x), next(NULL), prev(NULL) {} };

class SinglyList {
    Node* head;
public:
    SinglyList(): head(NULL) {}
    ~SinglyList() { while (head) { Node* p = head; head = head->next; delete p; } }
    void add(int x) { Node* p = new Node(x); p->next = head; head = p; }
    void remove(int x) {
        Node **p = &head;
        while (*p && (*p)->data != x) p = &(*p)->next;
        if (*p) { Node* t = *p; *p = t->next; delete t; }
    }
    void reverse() {
        Node *p = NULL, *c = head;
        while (c) { Node* n = c->next; c->next = p; p = c; c = n; }
        head = p;
    }
    void print() { for (Node* p = head; p; p = p->next) cout << p->data << " "; cout << "\n"; }
};
class DoublyList {
    Node* head;
public:
    DoublyList(): head(NULL) {}
    ~DoublyList() { while (head) { Node* p = head; head = head->next; delete p; } }
    void add(int x) {
        Node* p = new Node(x); p->next = head;
        if (head) head->prev = p;
        head = p;
    }
    void remove(int x) {
        Node* p = head;
        while (p && p->data != x) p = p->next;
        if (!p) return;
        if (p->prev) p->prev->next = p->next; else head = p->next;
        if (p->next) p->next->prev = p->prev;
        delete p;
    }
    void print() { for (Node* p = head; p; p = p->next) cout << p->data << " "; cout << "\n"; }
};
class CircularList {
    Node* tail;
public:
    CircularList(): tail(NULL) {}
    ~CircularList() {
        if (!tail) return;
        Node* p = tail->next; tail->next = NULL;
        while (p) { Node* n = p->next; delete p; p = n; }
    }
    void add(int x) {
        Node* p = new Node(x);
        if (!tail) tail = p, p->next = p;
        else p->next = tail->next, tail->next = p, tail = p;
    }
    void print() {
        if (!tail) return;
        Node* p = tail->next;
        do { cout << p->data << " "; p = p->next; } while (p != tail->next);
        cout << "\n";
    }
};
Node* mergeSorted(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->data < b->data) { a->next = mergeSorted(a->next, b); return a; }
    b->next = mergeSorted(a, b->next); return b;
}
int main() {
    SinglyList s;
    s.add(30); s.add(20); s.add(10);
    cout << "Singly list: "; s.print();
    s.remove(20); s.reverse();
    cout << "After delete and reverse: "; s.print();

    DoublyList d;
    d.add(3); d.add(2); d.add(1);
    cout << "Doubly list: "; d.print();
    d.remove(2); cout << "After delete: "; d.print();

    CircularList c;
    c.add(10); c.add(20); c.add(30);
    cout << "Circular playlist: "; c.print();

    Node* a = new Node(1); a->next = new Node(3); a->next->next = new Node(5);
    Node* b = new Node(2); b->next = new Node(4); b->next->next = new Node(6);
    Node* m = mergeSorted(a, b);
    cout << "Merged sorted lists: ";
    while (m) { cout << m->data << " "; Node* p = m; m = m->next; delete p; }
    cout << "\n";
    return 0;
}