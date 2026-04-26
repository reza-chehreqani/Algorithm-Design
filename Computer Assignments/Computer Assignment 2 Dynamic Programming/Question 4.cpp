#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

const long MOD = 1e9 + 7;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> x(n);
    for (auto &xi : x)
        cin >> xi;

    vector<long> prev(m + 2, 0), curr(m + 2, 0);
    if (x[0])
        prev[x[0]] = 1;
    else
        for (int j = 1; j < m + 1; j++)
            prev[j] = 1;

    for (int i = 1; i < n; i++) {
        if (x[i]) {
            fill(curr.begin(), curr.end(), 0);
            curr[x[i]] = (prev[x[i] - 1] + prev[x[i]] + prev[x[i] + 1]) % MOD;
        } else
            for (int j = 1; j < m + 1; j++)
                curr[j] = (prev[j - 1] + prev[j] + prev[j + 1]) % MOD;
        prev = curr;    
    }

    cout << accumulate(prev.begin(), prev.end(), 0LL) % MOD;
}