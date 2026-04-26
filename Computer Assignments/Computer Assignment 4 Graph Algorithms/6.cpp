#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, a, b, c, new_dist;
    cin >> n;
    vector<vector<int>> dist(n, vector<int>(n));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> dist[i][j];

    long cost = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            cost += dist[i][j];

    cin >> k;
    vector<long> ans(k);
    for (int x = 0; x < k; x++) {
        cin >> a >> b >> c; a--; b--;
        if (c < dist[a][b]) {
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    new_dist = min({dist[i][j], dist[i][a] + c + dist[b][j], dist[i][b] + c + dist[a][j]});
                    if (new_dist < dist[i][j]) {
                        cost -= (dist[i][j] - new_dist);
                        dist[i][j] = new_dist;
                        dist[j][i] = new_dist;
                    }
                }
        }
        ans[x] = cost;
    }

    for (int i = 0; i < ans.size(); i++)
        cout << ans[i] << ' ';
}