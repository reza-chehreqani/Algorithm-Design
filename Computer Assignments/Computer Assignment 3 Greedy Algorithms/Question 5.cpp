#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    long x;
    cin >> n >> x;
    vector<long> a(n);
    for (auto &ai : a)
        cin >> ai;
    
    sort(a.begin(), a.end());
    
    int ans = 0;
    for (int i = 0, j = n - 1; i <= j;) {
        if (a[i] + a[j] <= x) {
            ans++;
            i++;
            j--;
        } else {
            ans++;
            j--;
        }
    }

    cout << ans;
}