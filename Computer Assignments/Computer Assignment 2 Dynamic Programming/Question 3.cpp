#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> h(n), s(n);
    for (auto &hi : h)
        cin >> hi;
    for (auto &si : s)
        cin >> si;
    
    vector<int> prev(x + 1, 0), curr(x + 1);

    for (int i = 0; i < n; i++) {
        for (int j = 1; j < x + 1; j++)
            if (h[i] <= j)
                curr[j] = max(prev[j], prev[j - h[i]] + s[i]);
            else
                curr[j] = prev[j];
        prev = curr;
    }
    
    cout << curr[x];
}