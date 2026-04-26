#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string a, b;
    cin >> a >> b;

    vector<int> prev(b.length() + 1), curr(b.length() + 1);
    for (int i = 0; i < b.length() + 1; i++)
        prev[i] = i;

    for (int i = 0; i < a.length(); i++) {
        curr[0] = i + 1;
        for (int j = 0; j < b.length(); j++)
            if (a[i] == b[j])
                curr[j + 1] = prev[j];
            else
                curr[j + 1] = min({curr[j], prev[j], prev[j + 1]}) + 1;
        prev = curr;
    }

    cout << prev[b.length()];
}