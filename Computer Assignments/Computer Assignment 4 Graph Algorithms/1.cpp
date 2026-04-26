#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, rankv;

    DSU(int n) {
        parent.resize(n);
        rankv.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py)
            return false;
        
        if (rankv[px] < rankv[py])
            parent[px] = py;
        else if (rankv[px] > rankv[py])
            parent[py] = px;
        else {
            parent[py] = px;
            rankv[px]++;
        }
        return true;
    }
};

struct Edge {
    int u, v;
    long w;
};

vector<Edge> kruskal(int V, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](Edge a, Edge b) {
        return a.w < b.w;
    });

    DSU dsu(V);
    vector<Edge> mst;

    for (auto &edge : edges)
        if (dsu.unite(edge.u, edge.v))
            mst.push_back(edge);
    
    return mst;
}

int main() {
    int n, m, a, b;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (auto &edge : edges) {
        cin >> a >> b >> edge.w;
        edge.u = a - 1;
        edge.v = b - 1;
    }

    vector<Edge> mst = kruskal(n, edges);
    if (mst.size() < n - 1)
        cout << "IMPOSSIBLE";
    else {
        long long cost = 0;
        for (auto edge : mst)
            cost += edge.w;
        cout << cost;
    } 
}