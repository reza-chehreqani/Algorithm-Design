#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

struct Dinic {
    #define MAXN 10010
    int n = 0, m = 0;
    vector<int> a, b, h, pos, adj[MAXN];
    vector<ll> c, d;

    void add_edge(int u, int v, ll w){
        u--, v--;
        adj[u].push_back(m);
        adj[v].push_back(m);
        a.push_back(u);
        b.push_back(v);
        c.push_back(w);
        m++;
        n = max(n, max(u, v) + 1);
    }

    bool bfs(int s, int t, ll C){
        fill(h.begin(), h.end(), -1);
        h[s] = 0;
        queue<int> q;
        q.push(s);
        while(!q.empty()){
            int v = q.front(); q.pop();
            for(int w : adj[v]){
                if(a[w] == v && h[b[w]] == -1 && c[w] - d[w] >= C){
                    h[b[w]] = h[v] + 1;
                    q.push(b[w]);
                }
                if(b[w] == v && h[a[w]] == -1 && d[w] >= C){
                    h[a[w]] = h[v] + 1;
                    q.push(a[w]);
                }
            }
        }
        return h[t] != -1;
    }

    bool pump(int v, int t, ll f){
        if(v == t) return true;
        for(int &i = pos[v]; i < (int)adj[v].size(); i++){
            int w = adj[v][i];
            if(a[w] == v && c[w] - d[w] >= f && h[b[w]] == h[v] + 1){
                if(pump(b[w], t, f)){
                    d[w] += f;
                    return true;
                }
            }
            if(b[w] == v && d[w] >= f && h[a[w]] == h[v] + 1){
                if(pump(a[w], t, f)){
                    d[w] -= f;
                    return true;
                }
            }
        }
        return false;
    }

    ll solve(int s, int t){
        s--, t--;
        d.assign(m, 0);
        h.resize(n);
        pos.resize(n);
        ll ans = 0;
        for(ll C = (1LL << 30); C; C >>= 1){
            while(bfs(s, t, C)){
                fill(pos.begin(), pos.end(), 0);
                while(pump(s, t, C)) ans += C;
            }
        }
        return ans;
    }
};

int main () {
    int N, M;
    cin >> N >> M;
    Dinic dinic;
    for (int i = 1; i <= N; i++) {
        ll w;
        cin >> w;
        dinic.add_edge(2*i-1, 2*i, w);
    }
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        dinic.add_edge(2*a, 2*b-1, LONG_LONG_MAX);
        dinic.add_edge(2*b, 2*a-1, LONG_LONG_MAX);
    }

    cout << dinic.solve(1, 2*N);
}