#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (auto &pi : p) cin >> pi;

    vector<pair<int, int>> idx_abs(n);
    for (int i = 0; i < n; i++)
        idx_abs[i] = make_pair(i, abs(p[i]));
    sort(idx_abs.begin(), idx_abs.end(), [](pair<int, int> a, pair<int, int> b){
        return a.second < b.second;;
    });

    vector<bool> v(n, false);
    vector<int> equal_values_idx;
    int last_value;
    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (idx_abs[i].second != last_value) {
            for (auto equal_value_idx : equal_values_idx)
                v[equal_value_idx] = true;
            equal_values_idx.clear();
        }

        ans += min(accumulate(v.begin(), v.begin() + idx_abs[i].first, 0), accumulate(v.begin() + idx_abs[i].first, v.end(), 0));
        // v[idx_abs[i].first] = true;

        last_value = idx_abs[i].second;
        equal_values_idx.push_back(idx_abs[i].first);
    }

    cout << ans;
}