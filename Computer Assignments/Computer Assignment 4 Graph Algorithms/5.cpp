#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, a, b;
    cin >> n >> m;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        cin >> a >> b;
        adj[a - 1].push_back(b - 1);
        adj[b - 1].push_back(a - 1);
    }

    int ans = INT_MAX;
    for (int i = 0; i < n; i++) {
        queue<int> q;
        vector<int> dist(n, -1);
        vector<int> p(n);

        q.push(i);
        dist[i] = 0;
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u])
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    p[v] = u;
                    q.push(v);
                } else if (v != p[u])
                    ans = min(ans, dist[u] + dist[v] + 1);
        }
    }

    if (ans == INT_MAX)
        cout << -1;
    else
        cout << ans;
}