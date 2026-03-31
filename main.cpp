#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int MAXN = 3005;
int n, m;

struct Edge {
    int to, cap, rev;
};

vector<Edge> graph[MAXN];
int level[MAXN], iter[MAXN];
vector<pair<int, int>> edges;

inline void add_edge(int from, int to, int cap) {
    graph[from].push_back({to, cap, (int)graph[to].size()});
    graph[to].push_back({from, cap, (int)graph[from].size() - 1});
}

inline void init_graph() {
    for (int i = 1; i <= n; i++) {
        graph[i].clear();
    }
    for (auto& e : edges) {
        add_edge(e.first, e.second, 1);
    }
}

inline bool bfs(int s, int t) {
    for (int i = 1; i <= n; i++) level[i] = -1;
    level[s] = 0;
    queue<int> q;
    q.push(s);

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        if (v == t) return true;
        for (auto& e : graph[v]) {
            if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[v] + 1;
                q.push(e.to);
            }
        }
    }
    return false;
}

inline int dfs(int v, int t, int f) {
    if (v == t) return f;
    for (int& i = iter[v]; i < (int)graph[v].size(); i++) {
        Edge& e = graph[v][i];
        if (e.cap > 0 && level[v] < level[e.to]) {
            int d = dfs(e.to, t, min(f, e.cap));
            if (d > 0) {
                e.cap -= d;
                graph[e.to][e.rev].cap += d;
                return d;
            }
        }
    }
    return 0;
}

inline int max_flow(int s, int t) {
    int flow = 0;
    while (bfs(s, t)) {
        for (int i = 1; i <= n; i++) iter[i] = 0;
        int f;
        while ((f = dfs(s, t, 3)) > 0) {  // Cap flow at 3 since max degree is 3
            flow += f;
        }
    }
    return flow;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    edges.resize(m);

    for (int i = 0; i < m; i++) {
        cin >> edges[i].first >> edges[i].second;
    }

    long long total = 0;

    for (int a = 1; a <= n; a++) {
        for (int b = a + 1; b <= n; b++) {
            init_graph();
            total += max_flow(a, b);
        }
    }

    cout << total << endl;

    return 0;
}
