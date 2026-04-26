#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;

struct Dinic {
    #define MAXN 20009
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

bool is[1001];

int main() {
    for (int i = 2; i <= 1000; i++) is[i] = true;
    is[0] = false; is[1] = false;
    for (int i = 2; i <= 1000; i++) {
        for (int j = 2; j < i; j++) {
            if (is[j] && !(i%j)) {
                is[i] = false;
                break;
            }
        }
    }

    int N, Ai;
    cin >> N;
    vector<int> odd, even;
    odd.reserve(N); even.reserve(N);
    for (int i = 0; i < N; i++) {
        cin >> Ai;
        if (Ai % 2)
            odd.push_back(Ai);
        else
            even.push_back(Ai);
    }

    int no = odd.size(), ne = even.size();

    Dinic dinic;
    for (int i = 0; i < no; i++)
        for (int j = 0; j < ne; j++)
            if (is[odd[i] + even[j]])
                dinic.add_edge(i + 1, no + j + 1, 1);
    
    odd.clear(); even.clear();

    for (int i = 0; i < no; i++)
        dinic.add_edge(N + 1, i + 1, 1);
    for (int j = 0; j < ne; j++)
        dinic.add_edge(no + j + 1, N + 2, 1);
    
    cout << dinic.solve(N + 1, N + 2);
}