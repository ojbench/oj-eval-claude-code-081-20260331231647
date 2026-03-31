#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAXN = 3005;

struct Edge {
    int to, cap, rev;
};

class MaxFlow {
private:
    vector<Edge> graph[MAXN];
    bool visited[MAXN];
    int n;

public:
    MaxFlow(int n) : n(n) {}

    void addEdge(int from, int to, int cap) {
        graph[from].push_back({to, cap, (int)graph[to].size()});
        graph[to].push_back({from, cap, (int)graph[from].size() - 1});
    }

    bool bfs(int s, int t, vector<int>& level) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (auto& e : graph[v]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    int dfs(int v, int t, int f, vector<int>& level, vector<int>& iter) {
        if (v == t) return f;
        for (int& i = iter[v]; i < graph[v].size(); i++) {
            Edge& e = graph[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                int d = dfs(e.to, t, min(f, e.cap), level, iter);
                if (d > 0) {
                    e.cap -= d;
                    graph[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    int maxflow(int s, int t) {
        int flow = 0;
        vector<int> level(n + 1);
        vector<int> iter(n + 1);

        while (bfs(s, t, level)) {
            fill(iter.begin(), iter.end(), 0);
            int f;
            while ((f = dfs(s, t, 1e9, level, iter)) > 0) {
                flow += f;
            }
        }
        return flow;
    }

    void reset() {
        for (int i = 0; i <= n; i++) {
            graph[i].clear();
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> edges;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        edges.push_back({a, b});
    }

    long long total = 0;

    // Calculate max flow for all pairs (a, b) where a < b
    for (int a = 1; a <= n; a++) {
        for (int b = a + 1; b <= n; b++) {
            MaxFlow mf(n);
            for (auto& edge : edges) {
                mf.addEdge(edge.first, edge.second, 1);
            }
            total += mf.maxflow(a, b);
        }
    }

    cout << total << endl;

    return 0;
}
