#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

template<class T>
class ArrayStack {
    vector<T> a;
public:
    void push(T x) { a.push_back(x); }
    void pop() { if (!a.empty()) a.pop_back(); }
    T top() { return a.back(); }
    bool empty() { return a.empty(); }
};
template<class T>
class LinkedStack {
    struct Node { T data; Node* next; Node(T x, Node* n): data(x), next(n) {} };
    Node* head;
public:
    LinkedStack(): head(NULL) {}
    ~LinkedStack() { while (head) pop(); }
    void push(T x) { head = new Node(x, head); }
    void pop() { if (head) { Node* p = head; head = head->next; delete p; } }
    T top() { return head->data; }
    bool empty() { return head == NULL; }
};
bool balanced(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;
            char x = st.top(); st.pop();
            if ((c == ')' && x != '(') || (c == ']' && x != '[') || (c == '}' && x != '{')) return false;
        }
    }
    return st.empty();
}
int prec(char c) { return (c == '+' || c == '-') ? 1 : (c == '*' || c == '/') ? 2 : 0; }
string postfix(const string& s) {
    stack<char> st;
    string out;
    for (char c : s) {
        if (isspace(c)) continue;
        if (isdigit(c)) out += c, out += ' ';
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') out += st.top(), out += ' ', st.pop();
            if (!st.empty()) st.pop();
        } else {
            while (!st.empty() && prec(st.top()) >= prec(c)) out += st.top(), out += ' ', st.pop();
            st.push(c);
        }
    }
    while (!st.empty()) out += st.top(), out += ' ', st.pop();
    return out;
}
int evaluate(const string& p) {
    stack<int> st;
    for (int i = 0; i < (int)p.size(); i++) {
        if (isspace(p[i])) continue;
        if (isdigit(p[i])) st.push(p[i] - '0');
        else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            if (p[i] == '+') st.push(a + b);
            if (p[i] == '-') st.push(a - b);
            if (p[i] == '*') st.push(a * b);
            if (p[i] == '/') st.push(a / b);
        }
    }
    return st.top();
}
int main() {
    ArrayStack<int> a;
    LinkedStack<int> l;
    a.push(10); a.push(20); l.push(10); l.push(20);
    cout << "Array stack top: " << a.top() << "\n";
    cout << "Linked stack top: " << l.top() << "\n";
    a.pop(); l.pop();

    string expr[] = {"2+3*4", "(2+3)*4", "8/2+5", "9-3*2", "(8+4)/3"};
    cout << "\nExpression\tPostfix\t\tResult\n";
    for (string s : expr) {
        string p = postfix(s);
        cout << s << "\t\t" << p << "\t" << evaluate(p) << "\n";
    }
    cout << "\n{[()]} balanced: " << (balanced("{[()]}") ? "Yes" : "No");
    cout << "\n{[(])} balanced: " << (balanced("{[(])}") ? "Yes" : "No") << "\n";

    stack<string> undo;
    string text = "";
    string input[] = {"Hello", "Hello World", "Hello World!"};
    for (string s : input) { undo.push(text); text = s; }
    cout << "\nText: " << text << "\n";
    text = undo.top(); undo.pop();
    cout << "After undo: " << text << "\n";
    return 0;
}