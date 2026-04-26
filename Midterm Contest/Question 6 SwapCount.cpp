#include <iostream>
#include <vector>

using namespace std;

long solve(vector<long> &a) {
    if (a.size() == 1)
        return 0;

    vector<long> left(a.begin(), a.begin() + a.size() / 2), right(a.begin() + a.size() / 2, a.end());
    long ans = solve(left) + solve(right);

    for (int i = 0, j = 0; i < left.size() || j < right.size();) {
        if (i == left.size()) {
            a[i + j] = right[j];
            j++;
            ans += left.size() - i;
        } else if (j == right.size()) {
            a[i + j] = left[i];
            i++;
        } else if (left[i] > right[j]) {
            a[i + j] = right[j];
            j++;
            ans += left.size() - i;
        } else {
            a[i + j] = left[i];
            i++;
        }
    }

    return ans;
}

int main() {
    int n;
    cin >> n;
    vector<long> a(n);
    for (auto &ai : a) cin >> ai;

    cout << solve(a);
}