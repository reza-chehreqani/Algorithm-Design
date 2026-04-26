#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    long long c;
};

int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].c;
        edges[i].u--; edges[i].v--;
    }

    vector<long long> dist(n, 0);
    vector<int> p(n);
    dist[0] = 0;
    
    int up;
    for (int i = 0; i < 2 * n; i++) {
        up = -1;
        for (auto &e : edges)
            if (dist[e.u] + e.c < dist[e.v])
                dist[e.v] = dist[e.u] + e.c, p[e.v] = e.u, up = e.v;

        if (up == -1) {
            cout << "NO";
            exit(EXIT_SUCCESS);
        }
    }

    cout << "YES\n";
    while (n--) up = p[up];
    vector<int> ans;
    int v = up;
    do {
        ans.push_back(v + 1);
        v = p[v];
    } while (v != up);
    reverse(ans.begin(), ans.end());
    cout << up + 1;
    for (int a : ans) cout << ' ' << a;
}