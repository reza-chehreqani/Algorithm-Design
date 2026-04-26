#include <iostream>
#include <vector>

using namespace std;

const long MOD = 1e9 + 7;

int main() {
    int n;
    cin >> n;
    vector<vector<char>> table(n, vector<char>(n));
    for (auto &row : table)
        for (auto &x : row)
            cin >> x;

    vector<vector<long>> dp(n + 1, vector<long>(n + 1, 0));

    for (int i = 1; i < n + 1; i++)
        for (int j = 1; j < n + 1; j++)
            if (i == 1 && j == 1)
                dp[1][1] = 1;
            else if (table[i - 1][j - 1] == '.')
                dp[i][j] = (dp[i - 1][j] + dp[i][j - 1]) % MOD;

    cout << dp[n][n];
}