#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    long x;
    cin >> n >> x;
    vector<long> p(n);
    for (auto &pi : p) cin >> pi;

    sort(p.begin(), p.end());
    int j = n - 1;
    for (int i = 0; i <= j; j--)
        if (p[i] + p[j] <= x)
            i++;
    
    cout << n - j - 1;
}