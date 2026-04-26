#include <iostream>
#include <vector>

using namespace std;

void print_solution(vector<long> &a, vector<long> &b, vector<vector<long>> &sl, int i, int j) {
    if (i == 0 && j == 0)
        return;

    switch (sl[i][j]) {
    case 1:
        print_solution(a, b, sl, i - 1, j - 1);
        cout << a[i - 1] << ' ';
        break;
    case 2:
        print_solution(a, b, sl, i, j - 1);
        break;
    case 3:
        print_solution(a, b, sl, i - 1, j);
        break;
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<long> a(n), b(m);
    for (auto &ai : a) cin >> ai;
    for (auto &bi : b) cin >> bi;

    // vector<long> prev(m + 1, 0), curr(m + 1, 0);
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++)
    //         if (a[i] == b[j]) {
    //             curr[j + 1] = prev[j] + 1;
    //         } else
    //             curr[j + 1] = max(curr[j], prev[j + 1]);
    //     prev = curr;
    // }

    // cout << prev[m];

    vector<vector<long>> dp(n + 1, vector<long>(m + 1, 0)), sl(n + 1, vector<long>(m + 1, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i] == b[j]) {
                dp[i + 1][j + 1] = dp[i][j] + 1;
                sl[i + 1][j + 1] = 1;
            }
            else if (dp[i + 1][j] > dp[i][j + 1]) {
                dp[i + 1][j + 1] = dp[i + 1][j];
                sl[i + 1][j + 1] = 2;
            } else {
                dp[i + 1][j + 1] = dp[i][j + 1];
                sl[i + 1][j + 1] = 3;
            }
    
    cout << dp[n][m] << '\n';
    print_solution(a, b, sl, n, m);
}