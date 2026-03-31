#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>

using namespace std;

const int MAXN = 3005;
int n, m;

struct Edge {
    int to, cap, rev;
};

vector<Edge> graph[MAXN];
int level[MAXN], iter[MAXN];
vector<pair<int, int>> original_edges;

// Gomory-Hu tree
vector<pair<int, int>> tree[MAXN]; // {neighbor, weight}
int parent[MAXN];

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

    // Store which side of the cut each node is on
    for (int i = 1; i <= n; i++) {
        side[i] = (level[i] >= 0) ? 0 : 1;
    }

    return level[t] >= 0;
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

inline int max_flow(int s, int t, vector<int>& side) {
    init_graph();
    int flow = 0;
    while (bfs(s, t, side)) {
        for (int i = 1; i <= n; i++) iter[i] = 0;
        int f;
        while ((f = dfs(s, t, 3)) > 0) {
            flow += f;
        }
    }
    bfs(s, t, side); // Final BFS to get the cut
    return flow;
}

// Build Gomory-Hu tree
void build_gomory_hu_tree() {
    for (int i = 1; i <= n; i++) {
        parent[i] = 1;
        tree[i].clear();
    }

    for (int s = 2; s <= n; s++) {
        int t = parent[s];
        vector<int> side(n + 1);
        int flow = max_flow(s, t, side);

        // Add edge to tree
        tree[s].push_back({t, flow});
        tree[t].push_back({s, flow});

        // Update parent pointers for nodes on s's side
        for (int i = s + 1; i <= n; i++) {
            if (parent[i] == t && side[i] == side[s]) {
                parent[i] = s;
            }
        }
    }
}

// Find min weight on path from u to v in tree
int find_min_cut_value(int u, int v) {
    vector<int> visited(n + 1, 0);
    vector<int> parent_node(n + 1, -1);
    vector<int> parent_weight(n + 1, 0);

    queue<int> q;
    q.push(u);
    visited[u] = 1;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        if (node == v) break;

        for (auto& edge : tree[node]) {
            int next = edge.first;
            int weight = edge.second;
            if (!visited[next]) {
                visited[next] = 1;
                parent_node[next] = node;
                parent_weight[next] = weight;
                q.push(next);
            }
        }
    }

    // Find minimum weight on path from v to u
    int min_weight = 1000000;
    int curr = v;
    while (curr != u) {
        min_weight = min(min_weight, parent_weight[curr]);
        curr = parent_node[curr];
    }

    return min_weight;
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
            total += find_min_cut_value(a, b);
        }
    }

    cout << total << endl;

    return 0;
}
