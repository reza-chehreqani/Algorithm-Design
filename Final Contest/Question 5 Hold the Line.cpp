#include <bits/stdc++.h>
using namespace std;

typedef long long ll;


struct Edge {
    int u, v;
    ll w;
    bool f = true;
};

int main() {
    int N, M, u, v;
    ll w;
    cin >> N >> M;
    vector<Edge> edges(M);
    vector<vector<pair<int, ll>>> adj(N);
    for (int i = 0; i < M; i++) {
        cin >> u >> v >> w; u--; v--;
        edges[i] = {u, v, w};
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<ll> dist(N, LONG_LONG_MAX);

    priority_queue<pair<int, ll>, vector<pair<int, ll>>, greater<pair<int, ll>>> pq;

    dist[0] = 0;
    pq.push({0, 0});

    vector<ll> ver(N, LONG_LONG_MAX);
    vector<int> par(N);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                par[v] = u;
                ver[v] = w;
                pq.push({dist[v], v});
            } else if (dist[u] + w == dist[v]) {
                if (w < ver[v]) {
                    par[v] = u;
                    ver[v] = w;
                }
            }
        }
    }

    for (auto &e : edges)
        if (e.u != par[e.v] && e.v != par[e.u])
            e.f = false;

    ll ans = 0;
    for (int i = 0; i < M; i++) {
        if (edges[i].f)
            ans += edges[i].w;
    }
    cout << ans << '\n';
    for (int i = 0; i < M; i++) {
        if (edges[i].f)
            cout << i + 1 << ' ';
    }
}