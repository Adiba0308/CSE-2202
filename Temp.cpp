#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'

const ll INF = 1e18;

vector<bool> marked, markedDFSRecursive, m;
vector<int> parent, parentNode, topoList;
vector<ll> dist;
int cycle_start = -1, cycle_end = -1;

// ---------- BFS / DFS ----------
void visit(int a)
{
    cout << a << " ";
}

void BFS(vector<vector<int>> &G, int v)
{
    queue<int> q;
    q.push(v);
    cout << endl << "BFS : ";
    while (!q.empty()) {
        int a = q.front();
        q.pop();
        if (!marked[a]) {
            visit(a);
            marked[a] = true;
            for (int w : G[a])
                if (!marked[w]) q.push(w);
        }
    }
}

void DFS(vector<vector<int>> &G, int v)
{
    stack<int> s;
    s.push(v);
    cout << endl << "DFS : ";
    while (!s.empty()) {
        int a = s.top();
        s.pop();
        if (!marked[a]) {
            visit(a);
            marked[a] = true;
            for (int w : G[a])
                if (!marked[w]) s.push(w);
        }
    }
}

// ---------- Cycle detection (undirected, 1-indexed) ----------
bool dfs(vector<int> g[], int u, int par)
{
    m[u] = true;
    for (int w : g[u]) {
        if (w == par) continue;
        if (m[w]) {
            cycle_start = w;
            cycle_end = u;
            return true;
        }
        parent[w] = u;
        if (dfs(g, w, u)) return true;
    }
    return false;
}

bool cycle(vector<int> g[], int n)
{
    for (int i = 1; i <= n; i++)
        if (!m[i] && dfs(g, i, -1)) return true;
    return false;
}

// ---------- Topological sort (DAG, 0-indexed) ----------
void DFS_Recursive(vector<vector<int>> &G, int v)
{
    markedDFSRecursive[v] = true;
    for (int w : G[v])
        if (!markedDFSRecursive[w]) DFS_Recursive(G, w);
    topoList.push_back(v);
}

vector<int> topologicalSort(vector<vector<int>> &G, int n)
{
    markedDFSRecursive.assign(n, false);
    topoList.clear();
    for (int i = 0; i < n; i++)
        if (!markedDFSRecursive[i]) DFS_Recursive(G, i);
    reverse(topoList.begin(), topoList.end());
    return topoList;
}

// ---------- DAG shortest paths ----------
void initializeSingleSource(int n, int s)
{
    dist.assign(n, INF);
    parentNode.assign(n, -1);
    dist[s] = 0;
}

void relax(int u, int v, ll w)
{
    if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        parentNode[v] = u;
    }
}

void dagShortestPaths(vector<vector<pair<int, ll>>> &W, int n, int s)
{
    vector<vector<int>> G(n);
    for (int i = 0; i < n; i++)
        for (auto &e : W[i]) G[i].push_back(e.first);

    vector<int> order = topologicalSort(G, n);
    initializeSingleSource(n, s);

    for (int u : order) {
        if (dist[u] == INF) continue;
        for (auto &e : W[u]) relax(u, e.first, e.second);
    }
}

void printPath(int v)
{
    if (v == -1) return;
    printPath(parentNode[v]);
    cout << v << " ";
}

void input_DAG()
{
    int n, e, s;
    cin >> n >> e >> s;
    vector<vector<pair<int, ll>>> W(n);
    for (int i = 0; i < e; i++) {
        int a, b;
        ll w;
        cin >> a >> b >> w;
        W[a].push_back({b, w});
    }

    dagShortestPaths(W, n, s);

    for (int i = 0; i < n; i++) {
        cout << "dist[" << i << "] = ";
        if (dist[i] == INF) cout << "INF" << endl;
        else {
            cout << dist[i] << "   path: ";
            printPath(i);
            cout << endl;
        }
    }
}

void solve()
{
    // ===== 1. BFS and DFS (undirected, nodes from 1) =====
    // int n, e;
    // cin >> n >> e;
    // vector<vector<int>> g(n + 1);
    // for (int i = 0; i < e; i++) {
    //     int a, b;
    //     cin >> a >> b;
    //     g[a].push_back(b);
    //     g[b].push_back(a);
    // }
    // marked.assign(n + 1, false);
    // BFS(g, 1);
    // marked.assign(n + 1, false);   // reset before DFS
    // DFS(g, 1);

    // ===== 2. Cycle detection (undirected, nodes from 1) =====
    // int n, e;
    // cin >> n >> e;
    // vector<vector<int>> g(n + 1);
    // for (int i = 0; i < e; i++) {
    //     int a, b;
    //     cin >> a >> b;
    //     g[a].push_back(b);
    //     g[b].push_back(a);
    // }
    // m.assign(n + 1, false);
    // parent.assign(n + 1, -1);
    // if (!cycle(g.data(), n)) {
    //     cout << "IMPOSSIBLE" << endl;
    //     return;
    // }
    // vector<int> path = {cycle_start};
    // for (int i = cycle_end; i != cycle_start; i = parent[i])
    //     path.push_back(i);
    // path.push_back(cycle_start);
    // cout << path.size() << endl;
    // for (int p : path) cout << p << " ";

    // ===== 3. Topological sort (directed, no cycle, nodes from 0) =====
    // int n, e;
    // cin >> n >> e;
    // vector<vector<int>> g(n);
    // for (int i = 0; i < e; i++) {
    //     int a, b;
    //     cin >> a >> b;
    //     g[a].push_back(b);         // a -> b
    // }
    // for (int u : topologicalSort(g, n)) cout << u << " ";

    // ===== 4. DAG shortest paths (nodes from 0; input: n e source, then a b w) =====
    // input_DAG();
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

   // int t = 1;
    //cin >> t;

    //while(t--)
    //{
        solve();
    //}

    return 0;
}
