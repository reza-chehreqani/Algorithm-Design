#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int capacity;
    int rev;
};

struct EdmondsKarp {
    int n;
    vector<vector<Edge>> graph;
    vector<bool> visited;

    bool dfs(int v, int t, int f) {
        if (v == t) return true;
        visited[v] = true;

        for (auto &e : graph[v]) {
            if (!visited[e.to] && e.capacity > 0) {
                if (dfs(e.to, t, min(f, e.capacity))) {
                    e.capacity -= f;
                    graph[e.to][e.rev].capacity += f;
                    return true;
                }
            }
        }
        return false;
    }

    EdmondsKarp(int n) : n(n), graph(n), visited(n) {}

    void add_edge(int u, int v, int cap) {
        Edge a = {v, cap, (int)graph[v].size()};
        Edge b = {u, 0,   (int)graph[u].size()};
        graph[u].push_back(a);
        graph[v].push_back(b);
    }

    int max_flow(int s, int t) {
        int flow = 0;
        const int INF = 1e9;

        while (true) {
            fill(visited.begin(), visited.end(), false);
            if (!dfs(s, t, INF)) break;
            flow += INF;
        }
        return flow;
    }
};
