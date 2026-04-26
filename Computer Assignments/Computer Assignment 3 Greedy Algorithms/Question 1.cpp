#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// int partition__(vector<long>& arr, int left, int right, int pivotIndex) {
//     long pivotValue = arr[pivotIndex];
//     swap(arr[pivotIndex], arr[right]);
//     int storeIndex = left;

//     for (int i = left; i < right; i++) {
//         if (arr[i] < pivotValue) {
//             swap(arr[i], arr[storeIndex]);
//             storeIndex++;
//         }
//     }
//     swap(arr[storeIndex], arr[right]);
//     return storeIndex;
// }

// void nth_element__(vector<long>& arr, int n) {
//     int left = 0, right = arr.size() - 1;

//     while (left < right) {
//         int pivotIndex = left + (right - left) / 2;
//         int newPivot = partition__(arr, left, right, pivotIndex);

//         if (n == newPivot) {
//             return;
//         } else if (n < newPivot) {
//             right = newPivot - 1;
//         } else {
//             left = newPivot + 1;
//         }
//     }
// }

// void nth_element_(vector<long> &p, int first, int last, int k) {
//     if (first == last)
//         return;
    
//     long pivot = p[last];
//     int i = first, j = last - 1;
//     while (i < j) {
//         if (p[i] < pivot)
//             i++;
//         else if (p[j] >= pivot)
//             j--;
//         else {
//             swap(p[i], p[j]);
//             i++;
//             j--;
//         }
//     }

//     if (p[i] < pivot)
//         i++;
//     swap(p[i], p[last]);

//     if (i < k)
//         nth_element_(p, i + 1, last, k);
//     else if (i > k)
//         nth_element_(p, first, i - 1, k);
// }

int main() {
    int n;
    cin >> n;
    vector<long> p(n);
    for (auto &pi : p)
        cin >> pi;

    nth_element(p.begin(), p.begin() + n / 2, p.end());
    // nth_element_(p, 0, n - 1, n / 2);
    // nth_element__(p, n / 2);
    long L = p[n / 2];

    long long ans = 0;
    for (auto &pi : p)
        ans += abs(pi - L);
    
    cout << ans;
}