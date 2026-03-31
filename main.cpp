#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>

using namespace std;

const int MAXN = 3005;
const int LOG = 12; // log2(3000) + 1
const int INF = 1e9;
int n, m;

struct Edge {
    int to, cap, rev;
};

vector<Edge> graph[MAXN];
int level[MAXN], iter[MAXN];
vector<pair<int, int>> original_edges;

// Gomory-Hu tree with LCA preprocessing
vector<pair<int, int>> tree[MAXN]; // {neighbor, weight}
int parent_build[MAXN];
int parent_lca[MAXN][LOG];
int min_weight[MAXN][LOG];
int depth[MAXN];

inline void add_edge(int from, int to, int cap) {
    graph[from].push_back({to, cap, (int)graph[to].size()});
    graph[to].push_back({from, cap, (int)graph[from].size() - 1});
}

inline void init_graph() {
    for (int i = 1; i <= n; i++) {
        graph[i].clear();
    }
    for (auto& e : original_edges) {
        add_edge(e.first, e.second, 1);
    }
}

inline bool bfs(int s, int t, vector<int>& side) {
    for (int i = 1; i <= n; i++) level[i] = -1;
    level[s] = 0;
    queue<int> q;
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

    for (int i = 1; i <= n; i++) {
        side[i] = (level[i] >= 0) ? 0 : 1;
    }
    return level[t] >= 0;
}

inline int dfs_flow(int v, int t, int f) {
    if (v == t) return f;
    for (int& i = iter[v]; i < (int)graph[v].size(); i++) {
        Edge& e = graph[v][i];
        if (e.cap > 0 && level[v] < level[e.to]) {
            int d = dfs_flow(e.to, t, min(f, e.cap));
            if (d > 0) {
                e.cap -= d;
                graph[e.to][e.rev].cap += d;
                return d;
            }
        }
    }
    return 0;
}

inline int max_flow(int s, int t, vector<int>& side) {
    init_graph();
    int flow = 0;
    while (bfs(s, t, side)) {
        for (int i = 1; i <= n; i++) iter[i] = 0;
        int f;
        while ((f = dfs_flow(s, t, 3)) > 0) {
            flow += f;
        }
    }
    bfs(s, t, side);
    return flow;
}

void dfs_lca(int u, int p, int w) {
    parent_lca[u][0] = p;
    min_weight[u][0] = w;
    depth[u] = (p == 0) ? 0 : depth[p] + 1;

    for (int j = 1; j < LOG; j++) {
        if (parent_lca[u][j-1] != 0) {
            parent_lca[u][j] = parent_lca[parent_lca[u][j-1]][j-1];
            min_weight[u][j] = min(min_weight[u][j-1], min_weight[parent_lca[u][j-1]][j-1]);
        }
    }

    for (auto& edge : tree[u]) {
        if (edge.first != p) {
            dfs_lca(edge.first, u, edge.second);
        }
    }
}

int query_min_cut(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);

    int min_val = INF;

    // Bring u to same depth as v
    int diff = depth[u] - depth[v];
    for (int j = 0; j < LOG; j++) {
        if ((diff >> j) & 1) {
            min_val = min(min_val, min_weight[u][j]);
            u = parent_lca[u][j];
        }
    }

    if (u == v) return min_val;

    // Binary search for LCA
    for (int j = LOG - 1; j >= 0; j--) {
        if (parent_lca[u][j] != parent_lca[v][j]) {
            min_val = min(min_val, min(min_weight[u][j], min_weight[v][j]));
            u = parent_lca[u][j];
            v = parent_lca[v][j];
        }
    }

    min_val = min(min_val, min(min_weight[u][0], min_weight[v][0]));
    return min_val;
}

void build_gomory_hu_tree() {
    for (int i = 1; i <= n; i++) {
        parent_build[i] = 1;
        tree[i].clear();
    }

    for (int s = 2; s <= n; s++) {
        int t = parent_build[s];
        vector<int> side(n + 1);
        int flow = max_flow(s, t, side);

        tree[s].push_back({t, flow});
        tree[t].push_back({s, flow});

        for (int i = s + 1; i <= n; i++) {
            if (parent_build[i] == t && side[i] == side[s]) {
                parent_build[i] = s;
            }
        }
    }

    // Preprocess LCA
    memset(parent_lca, 0, sizeof(parent_lca));
    memset(min_weight, 0x3f, sizeof(min_weight));
    memset(depth, 0, sizeof(depth));
    dfs_lca(1, 0, INF);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    original_edges.resize(m);

    for (int i = 0; i < m; i++) {
        cin >> original_edges[i].first >> original_edges[i].second;
    }

    build_gomory_hu_tree();

    long long total = 0;
    for (int a = 1; a <= n; a++) {
        for (int b = a + 1; b <= n; b++) {
            total += query_min_cut(a, b);
        }
    }

    cout << total << endl;

    return 0;
}
