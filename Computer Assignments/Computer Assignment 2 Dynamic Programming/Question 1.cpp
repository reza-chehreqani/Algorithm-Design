#include <iostream>
#include <vector>

using namespace std;

const long MOD = 1000000007;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> c(n);
    for (auto &ci : c)
        cin >> ci;
    
    // vector<vector<long>> A(n + 1, vector<long>(x + 1));
    // for (int i = 0; i < n + 1; i++)
    //     A[i][0] = 1;
    // for (int j = 1; j < x + 1; j++)
    //     A[0][j] = 0;

    // for (int i = 1; i < n + 1; i++)
    //     for (int j = 1; j < x + 1; j++)
    //         if (j >= c[i - 1])
    //             A[i][j] = (A[i - 1][j] + A[i][j - c[i - 1]]) % MOD;
    //         else
    //             A[i][j] = A[i - 1][j];
    
    // cout << A[n][x];

    vector<long> prev(x + 1, 0), curr(x + 1);
    prev[0] = 1;

    for (int i = 1; i < n + 1; i++) {
        for (int j = 0; j < x + 1; j++)
            if (j >= c[i - 1])
                curr[j] = (prev[j] + curr[j - c[i - 1]]) % MOD;
            else
                curr[j] = prev[j];
        prev = curr;
    }
    
    cout << curr[x];
}