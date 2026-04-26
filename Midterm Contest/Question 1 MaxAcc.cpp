#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    long X;
    cin >> N >> X;
    vector<long> a(N);
    for (auto &ai : a) cin >> ai;

    vector<long> prev(X + 1, 0), curr(X + 1, 0);
    for (int i = 0; i < N; i++) {
        for (int j = 1; j < X + 1; j++)
            if (j >= a[i])
                curr[j] = max(prev[j], prev[j - a[i]] + 1);
            else
                curr[j] = prev[j];
        prev = curr;
    }

    cout << prev[X];
}