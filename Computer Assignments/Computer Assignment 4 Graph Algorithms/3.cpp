#include <bits/stdc++.h>
using namespace std;

vector<int> queries;

struct DSU {
    vector<int> p;
    vector<set<int>> comp;
    DSU(int n): p(n), comp(n) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        if (p[x] != x) p[x] = find(p[x]);
        return p[x];
    }
    void unite(int a, int b, int i) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (comp[a].size() < comp[b].size()) swap(a,b);
        p[b] = a;

        for (auto q : comp[b])
            if (comp[a].count(q)) {
                queries[q] = i + 1;
            } else
                comp[a].insert(q);
    }
};

int main() {
    int n, m, q, a, b;
    cin >> n >> m >> q;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> a >> b;
        edges[i].first = a - 1;
        edges[i].second = b - 1;
    }

    DSU dsu(n);
    queries.resize(q, -1);
    for (int i = 0; i < q; i++) {
        cin >> a >> b;
        if (a == b)
            queries[i] = 0;
        else {
            dsu.comp[a - 1].insert(i);
            dsu.comp[b - 1].insert(i);
        }
    }

    for (int i = 0; i < m; i++)
        dsu.unite(edges[i].first, edges[i].second, i);

    for (int i = 0; i < q; i++)
        cout << queries[i] << '\n';
}