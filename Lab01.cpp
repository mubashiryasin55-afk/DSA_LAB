#include <iostream>
#include <ctime>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
using namespace std;
using namespace chrono;

int linearSearch(const vector<int>& a, int x) {
    for (int i = 0; i < (int)a.size(); i++) if (a[i] == x) return i;
    return -1;
}
int binarySearch(const vector<int>& a, int x) {
    int l = 0, r = (int)a.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == x) return m;
        if (a[m] < x) l = m + 1; else r = m - 1;
    }
    return -1;
}
long long insertionSort(vector<int>& a) {
    long long c = 0;
    for (int i = 1; i < (int)a.size(); i++) {
        int x = a[i], j = i - 1;
        while (j >= 0) {
            c++;
            if (a[j] <= x) break;
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
    }
    return c;
}
long long selectionSort(vector<int>& a) {
    long long c = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int m = i;
        for (int j = i + 1; j < (int)a.size(); j++) {
            c++;
            if (a[j] < a[m]) m = j;
        }
        swap(a[i], a[m]);
    }
    return c;
}
template<class F>
double timeMs(F f) {
    clock_t t = clock();
    f();
    return 1000.0 * (clock() - t) / CLOCKS_PER_SEC;
}
int main() {
    mt19937 rng(42);
    vector<int> a(100000);
    for (int i = 0; i < (int)a.size(); i++) a[i] = i;
    uniform_int_distribution<int> d(0, 99999);
    const int Q = 1000000;
    volatile int result = 0;
    cout << "Search benchmark (" << Q << " queries)\n";
    cout << "Linear: " << timeMs([&]() {
        for (int i = 0; i < Q; i++) result += linearSearch(a, d(rng));
    }) << " ms\n";
    cout << "Binary: " << timeMs([&]() {
        for (int i = 0; i < Q; i++) result += binarySearch(a, d(rng));
    }) << " ms\n";

    cout << "\nSorting benchmark\nSize,Insertion(ms),Selection(ms),std::sort(ms)\n";
    int sizes[] = {1000, 3000, 5000, 10000};
    for (int n : sizes) {
        vector<int> base(n);
        for (int& x : base) x = d(rng);
        vector<int> b = base, c = base, e = base;
        double ti = timeMs([&]() { insertionSort(b); });
        double ts = timeMs([&]() { selectionSort(c); });
        double tt = timeMs([&]() { sort(e.begin(), e.end()); });
        cout << n << "," << ti << "," << ts << "," << tt << "\n";
    }

    cout << "\nInsertion-sort comparisons\n";
    vector<int> x(1000);
    for (int i = 0; i < 1000; i++) x[i] = i;
    cout << "Sorted: " << insertionSort(x) << "\n";
    reverse(x.begin(), x.end());
    cout << "Reverse: " << insertionSort(x) << "\n";
    for (int& v : x) v = d(rng);
    cout << "Random: " << insertionSort(x) << "\n";
    return 0;
}