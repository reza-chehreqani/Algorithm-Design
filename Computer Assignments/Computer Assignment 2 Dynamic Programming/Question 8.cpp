#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long> x(n);
    for (long &xi : x) cin >> xi;

    vector<long> dp = {0};
    for (int i = 0; i < n; i++) {
        int j = dp.size() - 1;
        while (x[i] <= dp[j]) j--;

        if (j == dp.size() - 1)
            dp.push_back(x[i]);
        else
            dp[j + 1] = x[i];
    }

    cout << dp.size() - 1;
}