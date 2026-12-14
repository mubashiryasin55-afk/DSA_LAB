#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

void mergeSort(vector<int>& a, vector<int>& t, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, t, l, m); mergeSort(a, t, m + 1, r);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) t[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= m) t[k++] = a[i++];
    while (j <= r) t[k++] = a[j++];
    for (i = l; i <= r; i++) a[i] = t[i];
}
int partition(vector<int>& a, int l, int r, int mode) {
    int p = l;
    if (mode == 1) p = l + rand() % (r - l + 1);
    if (mode == 2) {
        int m = l + (r - l) / 2;
        if (a[l] > a[m]) swap(a[l], a[m]);
        if (a[m] > a[r]) swap(a[m], a[r]);
        if (a[l] > a[m]) swap(a[l], a[m]);
        p = m;
    }
    swap(a[p], a[r]);
    int pivot = a[r], i = l - 1;
    for (int j = l; j < r; j++) if (a[j] <= pivot) swap(a[++i], a[j]);
    swap(a[i + 1], a[r]);
    return i + 1;
}
void quickSort(vector<int>& a, int l, int r, int mode) {
    if (l < r) {
        int p = partition(a, l, r, mode);
        quickSort(a, l, p - 1, mode);
        quickSort(a, p + 1, r, mode);
    }
}
int main() {
    srand(42);
    vector<int> original;
    for (int i = 1000; i >= 1; i--) original.push_back(i);
    vector<int> a = original, b = original, c = original, d = original;
    vector<int> temp(a.size());
    mergeSort(a, temp, 0, (int)a.size() - 1);
    quickSort(b, 0, (int)b.size() - 1, 0);
    quickSort(c, 0, (int)c.size() - 1, 1);
    quickSort(d, 0, (int)d.size() - 1, 2);
    vector<int> expected = original;
    sort(expected.begin(), expected.end());
    cout << "Merge sort correct: " << (a == expected ? "Yes" : "No") << "\n";
    cout << "Quick sort (first pivot) correct: " << (b == expected ? "Yes" : "No") << "\n";
    cout << "Quick sort (random pivot) correct: " << (c == expected ? "Yes" : "No") << "\n";
    cout << "Quick sort (median-of-three) correct: " << (d == expected ? "Yes" : "No") << "\n";
    cout << "All algorithms verified against std::sort.\n";
    return 0;
}