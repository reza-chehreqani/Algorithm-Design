#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n): p(n), r(n, 0) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        if (p[x] != x) p[x] = find(p[x]);
        return p[x];
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

void dfs(int v, int pe) {
    tin[v] = low[v] = timer++;
    for (auto [to, idx] : g[v]) {
        if (idx == pe) continue;
        if (tin[to] != -1) {
            low[v] = min(low[v], tin[to]);
        } else {
            dfs(to, idx);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v])
                ans[edges[idx].id] = "any";
        }
    }
}

struct Edge {
    int u, v, id;
    long w;
    string status = "none";
    bool operator<(Edge e) { return w < e.w; }
};

void kruskal(int n, vector<Edge> &edges) {
    sort(edges.begin(), edges.end());

    DSU dsu(n);

    int l = 0;
    for (int i = 1; i < edges.size(); i++) {
        if ()
    }


}


int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--;
        edges[i].v--;
        edges[i].id = i;
    }

    kruskal(n, edges);
}