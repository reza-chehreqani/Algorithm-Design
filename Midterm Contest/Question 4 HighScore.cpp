#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<vector<long>> table(N + 1, vector<long>(M + 1));
    for (int i = 1; i < N + 1; i++)
        for (int j = 1; j < M + 1; j++)
            cin >> table[i][j];
    
    vector<vector<long>> dp(N + 1, vector<long>(M + 1, -1));
    for (int i = 1; i < N + 1; i++)
        for (int j = 1; j < M + 1; j++)
            if (i == 1 && j == 1)
                dp[i][j] = table[i][j];
            else if (table[i][j] == -1)
                dp[i][j] = -1;
            else if (dp[i - 1][j] == -1 && dp[i][j - 1] == -1)
                dp[i][j] = -1;
            else if (dp[i - 1][j] == -1)
                dp[i][j] = dp[i][j - 1] + table[i][j];
            else if (dp[i][j - 1] == -1)
                dp[i][j] = dp[i - 1][j] + table[i][j];
            else
                dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]) + table[i][j];
    
    if (dp[N][M] == -1)
        cout << "IMPOSSIBLE";
    else
        cout << dp[N][M];
}