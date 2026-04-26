#include <iostream>
#include <vector>
#include <set>
#include <numeric>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> x(n);
    for (auto &xi : x) cin >> xi;

    // set<int> answers;
    // for (int i = 0; i < n; i++) {
    //     vector<int> new_values = {x[i]};
    //     for (auto ans : answers) 
    //         new_values.push_back(ans + x[i]);
    //     answers.insert(new_values.begin(), new_values.end());
    // }

    // cout << answers.size() << '\n';
    // for (auto ans : answers)
    //     cout << ans << ' ';

    vector<bool> dp(accumulate(x.begin(), x.end(), 0) + 1, false);
    dp[0] = true;
    for (int i = 0; i < n; i++)
        for (int j = dp.size() - 1; j >= 0; j--)
            if (dp[j])
                dp[j + x[i]] = true;
    
    cout << accumulate(dp.begin(), dp.end(), 0) - 1 << '\n';
    for (int i = 1; i < dp.size(); i++)
        if (dp[i])
            cout << i << ' ';
}