#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    long k;
    cin >> n >> m >> k;
    vector<long> a(n), b(m);
    for (auto &ai : a) cin >> ai;
    for (auto &bi : b) cin >> bi;

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    int ans = 0;
    for (int i = 0, j = 0; i < n && j < m;)
        if (a[i] + k < b[j])
            i++;
        else if (a[i] - k > b[j])
            j++;
        else {
            ans++;
            i++;
            j++;
        }
    
    cout << ans;
}