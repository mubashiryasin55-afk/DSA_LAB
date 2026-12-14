#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
#include <cstdlib>
using namespace std;

class CircularQueue {
    vector<int> a;
    int front, rear, count;
public:
    CircularQueue(int n): a(n), front(0), rear(0), count(0) {}
    bool empty() { return count == 0; }
    bool full() { return count == (int)a.size(); }
    void enqueue(int x) {
        if (full()) { cout << "Queue full\n"; return; }
        a[rear] = x; rear = (rear + 1) % a.size(); count++;
    }
    void dequeue() {
        if (empty()) { cout << "Queue empty\n"; return; }
        cout << a[front] << " "; front = (front + 1) % a.size(); count--;
    }
};
struct Truck { int id, arrival, priority; };
struct Compare {
    bool operator()(Truck a, Truck b) const {
        if (a.priority == b.priority) return a.arrival > b.arrival;
        return a.priority < b.priority;
    }
};
double simulate(int bays) {
    int arrival[] = {0, 1, 3, 4, 6, 7, 9, 10, 12, 13};
    int freeAt[3] = {0, 0, 0}, wait = 0;
    for (int i = 0; i < 10; i++) {
        int b = 0;
        for (int j = 1; j < bays; j++) if (freeAt[j] < freeAt[b]) b = j;
        int start = max(arrival[i], freeAt[b]);
        wait += start - arrival[i];
        freeAt[b] = start + 4;
    }
    return wait / 10.0;
}
int main() {
    CircularQueue q(5);
    q.enqueue(10); q.enqueue(20); q.enqueue(30);
    cout << "Circular queue dequeue: "; q.dequeue(); q.dequeue(); cout << "\n";

    cout << "\nSilo simulation (average waiting time)\n";
    for (int bays = 1; bays <= 3; bays++)
        cout << bays << " bay(s): " << simulate(bays) << "\n";

    queue<int> fifo;
    fifo.push(1); fifo.push(2); fifo.push(3);
    cout << "\nFIFO order: ";
    while (!fifo.empty()) { cout << fifo.front() << " "; fifo.pop(); }

    priority_queue<Truck, vector<Truck>, Compare> pq;
    pq.push({1, 0, 1}); pq.push({2, 1, 3}); pq.push({3, 2, 2});
    cout << "\nPriority order (truck IDs): ";
    while (!pq.empty()) { cout << pq.top().id << " "; pq.pop(); }
    cout << "\n";
    return 0;
}