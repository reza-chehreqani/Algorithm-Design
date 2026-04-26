#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N;
    long W;
    cin >> N >> W;
    vector<long> w(N);
    vector<int> v(N);
    for (int i = 0; i < N; i++)
        cin >> w[i] >> v[i];

    long sum = accumulate(v.begin(), v.end(), 0L);
    vector<long> prev(sum + 1, W + 1), curr(sum + 1);
    prev[0] = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 1; j < sum + 1; j++)
            if (j < v[i])
                curr[j] = prev[j];
            else
                curr[j] = min(prev[j], prev[j - v[i]] + w[i]);
        prev = curr;
    }

    for (int j = sum;; j--)
        if (prev[j] <= W) {
            cout << j;
            break;
        }
}