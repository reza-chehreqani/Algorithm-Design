#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct movie {
    long start, end;
};

int main() {
    int n;
    cin >> n;
    vector<movie> m(n);
    for (auto &mi : m)
        cin >> mi.start >> mi.end;

    sort(m.begin(), m.end(), [](movie a, movie b){
            return a.end < b.end;
        }
    );

    int ans = 1;
    long last_end = m[0].end;
    for (int i = 1; i < n; i++)
        if (m[i].start >= last_end) {
            ans++;
            last_end = m[i].end;
        }
    
    cout << ans;
}