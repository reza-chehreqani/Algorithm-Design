#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

// struct Edge {
//     int u, v;
//     ll w;
// };

int main() {
    int N, M, K, u, v, t, w;
    cin >> N >> M >> K;
    vector<vector<pii>> adj(N);
    for (int i = 0; i < M; i++) {
        cin >> u >> v >> w; u--; v--;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vector<vector<int>> p(N), pp(N);
    for (int i = 0; i < K; i++) {
        cin >> u >> v >> t;
        u--; v--; t--;
        p[t].push_back(v);
        pp[v].push_back(u);
    }

    vector<long> dist(N, LONG_LONG_MAX);
    vector<int> par(N);
    priority_queue<pii, vector<pii>, greater<pii>> pq;

    dist[0] = 0;
    pq.push({0, 0});

    bool found = false;
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                if (find(p[v].begin(), p[v].end(), u) == p[v].end() || find(pp[u].begin(), pp[u].end(), par[u]) == pp[u].end()) {
                    dist[v] = dist[u] + w;
                    par[v] = u;
                    pq.push({dist[v], v});

                    if (v == N - 1)
                        found = true;
                }
            }
        }
    }

    if (found) {
        cout << dist[N - 1] << '\n';
        vector<int> ans;
        int a = N - 1;
        while (a != 0) {
            ans.push_back(a);
            a = par[a];
        }
        ans.push_back(a);

        reverse(ans.begin(), ans.end());
        for (auto a : ans)
            cout << a + 1 << ' ';
    }
    else
        cout << -1;
}