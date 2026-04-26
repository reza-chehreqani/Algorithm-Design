#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

const int maxn = 3000000;
int par[maxn], sz[maxn];

int getpar(int v){
    return (v == par[v] ? v : par[v] = getpar(par[v]));
}

void merge_set(int u, int v){
    u = getpar(u);
    v = getpar(v);
    if(u == v) return;
    if(sz[u] > sz[v]) swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
}

void init_dsu(int n){
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1;
}

struct Edge {
    int u, v, idx;
    ll w;
};

vector<int> ans;

void unify(vector<Edge>& edges, int l, int r) {
    for (int i = l; i < r; i++)
        if(getpar(edges[i].u) == getpar(edges[i].v))
            ans.push_back(edges[i].idx);
    for (int i = l; i < r; i++)
        merge_set(edges[i].u, edges[i].v);
}

void kruskal(int n, vector<Edge>& edges){
    sort(edges.begin(), edges.end(),
         [](auto &a, auto &b){ return a.w < b.w; });
    init_dsu(n);

    int l = 0;
    for (int i = 1; i < edges.size(); i++) {
        if (edges[i].w != edges[l].w) {
            unify(edges, l, i);
            l = i;
        }
    }
    unify(edges, l, edges.size());

    // for(auto &e : edges){
    //     if(getpar(e.u) != getpar(e.v)){
    //         merge_set(e.u, e.v);
    //     }
    // }
}

int main() {
    int N, M;
    cin >> N >> M;
    vector<Edge> edges(M);
    for (int i = 0; i < M; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].idx = i + 1;
    }
    
    kruskal(N, edges);

    cout << ans.size() << '\n';
    sort(ans.begin(), ans.end());
    for (auto &a : ans) cout << a << ' ';
}