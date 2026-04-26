#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void sort_(vector<int> &p, int first, int last) {
    if (first >= last) return;
    
    int pivot = p[last];
    int i = first, j = last - 1;
    
    while (i < j) {
        if (p[i] < pivot) {
            i++;
        } else if (p[j] >= pivot) {
            j--;
        } else {
            swap(p[i], p[j]);
            i++;
            j--;
        }
    }
    
    if (p[i] < pivot) i++;
    swap(p[i], p[last]);
    
    if (i + 1 <= last) sort_(p, i + 1, last);
    if (first <= i - 1) sort_(p, first, i - 1);
}

int main() {
    int N, X;
    cin >> N >> X;
    vector<int> a(N);
    for (auto &ai : a)
        cin >> ai;
    
    // sort(a.begin(), a.end());
    sort_(a, 0, N - 1);

    int i = 0, sum = 0;
    for (; i < N; i++) {
        sum += a[i];
        if (sum > X)
            break;
    }

    cout << i;
}