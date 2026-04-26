#include <iostream>
#include <vector>

using namespace std;

void solve(vector<int> &a, int l, int r, int &k) {
    int len = r - l;
    if (k == 0 || len == 1)
        return;

    int mid = (l + r) / 2;

    vector<int> tmp((len + 1) / 2);
    for (int i = 0; i < (len + 1) / 2; i++)
        tmp[i] = a[l + i];
    for (int i = 0; i < len / 2; i++)
        a[l + i] = a[l + i + (len + 1) / 2];
    for (int i = 0; i < (len + 1) / 2; i++)
        a[l + i + len / 2] = tmp[i];
    
    k = k - 2;
    solve(a, l, mid, k);
    solve(a, mid, r, k);
}

int main() {
    int k, n;
    cin >> n >> k;

    if (k % 2 == 0) {
        cout << -1;
        return EXIT_SUCCESS;
    }

    vector<int> a(n);
    for (int i = 0; i < n; i++)
        a[i] = i + 1;

    k = k - 1;
    solve(a, 0, n, k);

    if (k != 0) {
        cout << -1;
        return EXIT_SUCCESS;
    }

    for (int i = 0; i < n; i++)
        cout << a[i] << ' ';
}