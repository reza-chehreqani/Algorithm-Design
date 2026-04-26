#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

const int maxn = 3000000;
int par[maxn], ans[maxn];
set<int> queries[maxn];

int getpar(int v){
    return (v == par[v] ? v : par[v] = getpar(par[v]));
}

void merge_set(int u, int v, int i){
    u = getpar(u);
    v = getpar(v);
    if(u == v) return;
    if(queries[u].size() > queries[v].size()) swap(u, v);
    par[u] = v;
    // sz[v] += sz[u];
    for (auto &q : queries[u]) {
        if (queries[v].count(q))
            ans[q] = i;
        else
            queries[v].insert(q);
    }
}

void init_dsu(int n){
    for(int i = 1; i <= n; i++)
        par[i] = i;
}

int main() {
    int N, M, Q, a, b;
    cin >> N >> M >> Q;
    vector<pii> edges(M);
    for (auto &e : edges)
        cin >> e.first >> e.second;
    
    init_dsu(N);

    for (int i = 0; i < Q; i++) {
        cin >> a >> b;
        queries[a].insert(i);
        queries[b].insert(i);
    }

    for (int i = M - 1; i >= 0; i--)
        merge_set(edges[i].first, edges[i].second, i + 1);

    for (int i = 0; i < Q; i++) cout << ans[i] << '\n';
}