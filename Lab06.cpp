#include <iostream>
#include <algorithm>
#include <vector>
#include <list>
#include <string>
#include <unordered_map>
#include <sstream>
using namespace std;

size_t hashString(const string& s, size_t m) {
    size_t h = 0;
    for (unsigned char c : s) h = (h * 31 + c) % m;
    return h;
}
class ChainHash {
    vector<list<pair<int, string> > > table;
public:
    int collisions;
    ChainHash(int n): table(n), collisions(0) {}
    void insert(int id, string name) {
        int h = id % table.size();
        if (!table[h].empty()) collisions++;
        for (auto& p : table[h]) if (p.first == id) { p.second = name; return; }
        table[h].push_back(make_pair(id, name));
    }
    void search(int id) {
        for (auto p : table[id % table.size()])
            if (p.first == id) { cout << id << ": " << p.second << "\n"; return; }
        cout << "Not found\n";
    }
};
class LinearHash {
    vector<int> key, state;
    int size;
public:
    int collisions, probes;
    LinearHash(int n): key(n), state(n, 0), size(n), collisions(0), probes(0) {}
    void insert(int x) {
        int h = x % size;
        for (int i = 0; i < size; i++) {
            int p = (h + i) % size; probes++;
            if (state[p] != 1) { key[p] = x; state[p] = 1; return; }
            collisions++;
        }
    }
    bool search(int x) {
        int h = x % size;
        for (int i = 0; i < size; i++) {
            int p = (h + i) % size; probes++;
            if (state[p] == 0) return false;
            if (state[p] == 1 && key[p] == x) return true;
        }
        return false;
    }
    void remove(int x) {
        int h = x % size;
        for (int i = 0; i < size; i++) {
            int p = (h + i) % size;
            if (state[p] == 0) return;
            if (state[p] == 1 && key[p] == x) { state[p] = 2; return; }
        }
    }
};
int main() {
    ChainHash students(11);
    students.insert(101, "Ali"); students.insert(112, "Sara");
    students.insert(123, "Ahmed"); students.insert(104, "Ayesha");
    cout << "Separate chaining:\n";
    students.search(101); students.search(123);
    cout << "Collisions: " << students.collisions << "\n";

    cout << "\nLinear probing with tombstone deletion:\n";
    LinearHash h(11);
    h.insert(21); h.insert(32); h.insert(43);
    cout << "Search 32: " << (h.search(32) ? "Found" : "Not found") << "\n";
    h.remove(32);
    cout << "Search 32 after deletion: " << (h.search(32) ? "Found" : "Not found") << "\n";
    cout << "Collisions: " << h.collisions << ", probes: " << h.probes << "\n";

    cout << "\nProbe comparison at different load factors\n";
    int factors[] = {5, 7, 9};
    for (int count : factors) {
        LinearHash t(101);
        for (int i = 0; i < count * 10; i++) t.insert(i * 17 + 3);
        cout << "Load factor " << count / 10.0 << ": collisions=" << t.collisions
             << ", probes=" << t.probes << "\n";
    }

    cout << "\nEnter a line of text for word frequencies:\n";
    string line, word;
    getline(cin, line);
    if (line.empty()) getline(cin, line);
    unordered_map<string, int> freq;
    stringstream ss(line);
    while (ss >> word) {
        for (char& c : word) if (c >= 'A' && c <= 'Z') c += 32;
        freq[word]++;
    }
    vector<pair<string, int> > words(freq.begin(), freq.end());
    sort(words.begin(), words.end(), [](const pair<string,int>& a, const pair<string,int>& b) {
        return a.second > b.second;
    });
    cout << "Top words:\n";
    for (int i = 0; i < (int)words.size() && i < 10; i++)
        cout << words[i].first << ": " << words[i].second << "\n";
    return 0;
}