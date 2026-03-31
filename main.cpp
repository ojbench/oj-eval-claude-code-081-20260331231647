#include <iostream>
#include <vector>
#include <queue>
#include <cstring>

using namespace std;

const int MAXN = 3005;
const int LOG = 12;
const int INF = 1e9;
int n, m;

vector<pair<int, int>> original_edges;
int cap[MAXN][MAXN];

// Gomory-Hu tree with LCA
vector<pair<int, int>> tree[MAXN];
int parent_build[MAXN];
int parent_lca[MAXN][LOG];
int min_weight[MAXN][LOG];
int depth[MAXN];

// Simple BFS-based max flow for unit capacity graphs
int max_flow_simple(int s, int t, vector<int>& side) {
    // Reset capacities
    memset(cap, 0, sizeof(cap));
    for (auto& e : original_edges) {
        cap[e.first][e.second] = cap[e.second][e.first] = 1;
    }

    int flow = 0;
    int parent[MAXN];

    while (true) {
        memset(parent, -1, sizeof(parent));
        queue<int> q;
        q.push(s);
        parent[s] = s;

        while (!q.empty() && parent[t] == -1) {
            int u = q.front();
            q.pop();

            for (int v = 1; v <= n; v++) {
                if (parent[v] == -1 && cap[u][v] > 0) {
                    parent[v] = u;
                    q.push(v);
                }
            }
        }

        if (parent[t] == -1) break;

        // Augment flow
        int v = t;
        while (v != s) {
            int u = parent[v];
            cap[u][v]--;
            cap[v][u]++;
            v = u;
        }
        flow++;
    }

    // Compute cut
    memset(parent, -1, sizeof(parent));
    queue<int> q;
    q.push(s);
    parent[s] = s;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = 1; v <= n; v++) {
            if (parent[v] == -1 && cap[u][v] > 0) {
                parent[v] = u;
                q.push(v);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        side[i] = (parent[i] != -1) ? 0 : 1;
    }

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

    int diff = depth[u] - depth[v];
    for (int j = 0; j < LOG; j++) {
        if ((diff >> j) & 1) {
            min_val = min(min_val, min_weight[u][j]);
            u = parent_lca[u][j];
        }
    }

    if (u == v) return min_val;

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
        int flow = max_flow_simple(s, t, side);

        tree[s].push_back({t, flow});
        tree[t].push_back({s, flow});

        for (int i = s + 1; i <= n; i++) {
            if (parent_build[i] == t && side[i] == side[s]) {
                parent_build[i] = s;
            }
        }
    }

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
