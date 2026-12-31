// ===================== HEADER (paste first) =====================
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl "\n"
#define no "NO"
#define yes "YES"
#define For(i, n) for (int i = 0; i < n; i++)
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
const int INF = 1e18;
const int MOD = 1e9 + 7;

// code goes here (paste ONE block)

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t = 1;
    //cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

// ===================== BFS =====================
vector<bool> marked;

void visit(int a) {
    cout << a << " ";
}

void BFS(vector<vector<int>> &G, int v) {
    queue<int> q;
    q.push(v);
    cout << endl << "BFS : ";
    while (!q.empty()) {
        int a = q.front(); q.pop();
        if (!marked[a]) {
            visit(a);
            marked[a] = true;
            for (int w : G[a]) {
                if (!marked[w]) q.push(w);
            }
        }
    }
}

void solve() {
    int n, e; cin >> n >> e;            // nodes, edges
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < e; i++) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);              // directed
        g[b].push_back(a);              // undirected: remove if directed
    }
    int s; cin >> s;                    // start node
    marked.assign(n + 1, false);
    BFS(g, s);
}

// ===================== DFS (stack) =====================
vector<bool> marked;

void visit(int a) {
    cout << a << " ";
}

void DFS(vector<vector<int>> &G, int v) {
    stack<int> s;
    s.push(v);
    cout << endl << "DFS : ";
    while (!s.empty()) {
        int a = s.top(); s.pop();
        if (!marked[a]) {
            visit(a);
            marked[a] = true;
            for (int w : G[a]) {
                if (!marked[w]) s.push(w);
            }
        }
    }
}

void solve() {
    int n, e; cin >> n >> e;            // nodes, edges
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < e; i++) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);              // directed
        g[b].push_back(a);              // undirected: remove if directed
    }
    int s; cin >> s;                    // start node
    marked.assign(n + 1, false);
    DFS(g, s);
}

// ===================== TOPOLOGICAL SORT =====================
vector<bool> marked;
vector<int> topoList;

void DFS_Recursive(vector<vector<int>> &G, int v) {
    //cout << v << " ";
    marked[v] = true;
    for (int i = 0; i < G[v].size(); i++) {
        int w = G[v][i];
        if (!marked[w]) {
            DFS_Recursive(G, w);
        }
    }
    topoList.insert(topoList.begin(), v);
}

vector<int> topologicalSort(vector<vector<int>> &G, int n) {
    marked.assign(n, false);
    topoList.clear();
    for (int i = 0; i < n; i++) {
        if (!marked[i]) {
            DFS_Recursive(G, i);
        }
    }
    return topoList;
}

void solve() {
    int n, e; cin >> n >> e;            // nodes, edges
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < e; i++) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);              // directed
    }
    vector<int> topo = topologicalSort(g, n + 1);
    For(i, topo.size()) if (topo[i] != 0) cout << topo[i] << " ";   // skip node 0
}



// ===================== DAG SHORTEST PATH =====================
vector<bool> marked;
vector<int> topoList;
vector<int> dist, parentNode;

void DFS_Recursive(vector<vector<int>> &G, int v) {
    marked[v] = true;
    for (int i = 0; i < G[v].size(); i++) {
        int w = G[v][i];
        if (!marked[w]) {
            DFS_Recursive(G, w);
        }
    }
    topoList.insert(topoList.begin(), v);
}

vector<int> topologicalSort(vector<vector<int>> &G, int n) {
    marked.assign(n, false);
    topoList.clear();
    for (int i = 0; i < n; i++) {
        if (!marked[i]) {
            DFS_Recursive(G, i);
        }
    }
    return topoList;
}

void initializeSingleSource(int n, int s) {
    dist.assign(n, INF);
    parentNode.assign(n, -1);
    dist[s] = 0;
}

void relax(int u, int v, int w) {
    if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        parentNode[v] = u;
    }
}

void dagShortestPaths(vector<vector<pair<int,int>>> &W, int n, int s) {
    vector<vector<int>> G(n);
    for (int i = 0; i < n; i++) {
        for (auto &e : W[i]) G[i].push_back(e.first);
    }
    vector<int> order = topologicalSort(G, n);
    initializeSingleSource(n, s);
    for (int i = 0; i < order.size(); i++) {
        int u = order[i];
        if (dist[u] == INF) continue;
        for (auto &e : W[u]) {
            relax(u, e.first, e.second);
        }
    }
}

void printPath(int v) {
    if (v == -1) return;
    printPath(parentNode[v]);
    cout << v << " ";
}

void solve() {
    int n, e, s; cin >> n >> e >> s;    // nodes, edges, start
    // weighted input: only DAG uses this
    vector<vector<pair<int,int>>> W(n + 1);
    for (int i = 0; i < e; i++) {
        int a, b, w; cin >> a >> b >> w;
        W[a].push_back({b, w});         // directed
    }
    dagShortestPaths(W, n + 1, s);
    for (int i = 1; i <= n; i++) {
        cout << "dist[" << i << "] = ";
        if (dist[i] == INF) cout << "INF" << endl;
        else {
            cout << dist[i] << "   path: ";
            printPath(i);
            cout << endl;
        }
    }
}

// ===================== BIPARTITE CHECK =====================
vector<int> c;

bool biPartite(vector<vector<int>> &g, int n) {
    c.assign(n + 1, -1);                // reset colors every call
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (c[i] == -1) {
            c[i] = 0; q.push(i);
            while (!q.empty()) {
                int x = q.front(); q.pop();
                for (int w : g[x]) {
                    if (c[w] == -1) {
                        c[w] = 1 - c[x]; q.push(w);
                    }
                    else if (c[w] == c[x]) return false;
                }
            }
        }
    }
    return true;
}

void solve() {
    int n, e; cin >> n >> e;            // nodes, edges
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < e; i++) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);              // directed
        g[b].push_back(a);              // undirected
    }
    cout << (biPartite(g, n) ? yes : no) << endl;
}

// ===================== SHORTEST PATH (no weights) =====================
vector<int> shortestPath(vector<vector<int>> &g, int n, int s, int tr) {
    vector<int> dist(n + 1, -1);
    vector<int> par(n + 1, -1);
    queue<int> q; q.push(s); dist[s] = 0;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int w : g[x]) {
            if (dist[w] == -1) {
                dist[w] = dist[x] + 1;
                par[w] = x; q.push(w);
            }
        }
    }
    vector<int> path;
    if (dist[tr] == -1) return path;
    for (int x = tr; x != -1; x = par[x]) path.push_back(x);
    reverse(path.begin(), path.end());
    return path;
}


void solve() {
    int n, e; cin >> n >> e;            // nodes, edges
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < e; i++) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);              // directed
        g[b].push_back(a);              // undirected: remove if directed
    }
    int s, tr; cin >> s >> tr;          // start, target
    vector<int> path = shortestPath(g, n, s, tr);
    if (path.empty()) { cout << "No path" << endl; return; }
    for (int x : path) cout << x << " ";
    cout << endl;
}

// ===================== CYCLE (undirected) =====================
vector<bool> marked;

bool cycle(vector<vector<int>> &g, int n) {
    marked.assign(n + 1, false);
    queue<pair<int,int>> q;
    for (int i = 1; i <= n; i++) {
        if (!marked[i]) {
            marked[i] = true; q.push({i, -1});
            while (!q.empty()) {
                auto x = q.front(); q.pop();
                for (auto w : g[x.first]) {
                    if (marked[w] && w != x.second) return true;
                    else if (!marked[w]) {
                        marked[w] = true; q.push({w, x.first});
                    }
                }
            }
        }
    }
    return false;
}

void solve() {
    int n, e; cin >> n >> e;            // nodes, edges
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < e; i++) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);              // directed
        g[b].push_back(a);              // undirected
    }
    cout << (cycle(g, n) ? yes : no) << endl;
}

// ===================== CYCLE (directed) =====================

vector < vector < int >> g;
vector < int > col, par, cyc; // 0 new, 1 running, 2 done
bool dfs(int u) {
    col[u] = 1;
    for (int v: g[u]) {
        if (col[v] == 0) {
            par[v] = u;
            if (dfs(v)) return true;
        }
        else if (col[v] == 1) { // cycle found
            cyc.push_back(v);
            for (int x = u; x != v; x = par[x])
                cyc.push_back(x);
            cyc.push_back(v);
            reverse(all(cyc));
            return true;
        }
    }
    col[u] = 2;
    return false;
}

void solve() {
    int n, m;
    cin >> n >> m; // nodes, edges
    g.assign(n + 1, {});
    cyc.clear();
    col.assign(n + 1, 0);
    par.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    for (int i = 1; i <= n; i++) {
        if (col[i] == 0 && dfs(i)) {
            cout << "Cycle: ";
            for(auto x : cyc) cout << x << " ";
            return;
        }
    }
    cout << "No cycle" << endl;
}
 
// ===================== course schedule =====================

vector < bool > marked;
vector < bool > markedDFSRecursive;
vector < int > topoList;
 
void DFS_Recursive(vector < vector < int >> & G, int v)
{
    //cout << v << " ";
    markedDFSRecursive[v] = true;
 
    for (int i = 0; i < G[v].size(); i++)
    {
        int w = G[v][i];
 
        if (!markedDFSRecursive[w])
        {
            DFS_Recursive(G, w);
        }
    }
    topoList.push_back(v); 
}

vector < int > topologicalSort(vector < vector < int >> & G, int n)
{
    markedDFSRecursive.assign(n+1, false);
    topoList.clear();
 
    for (int i = 1; i <= n; i++)
    {
        if (!markedDFSRecursive[i])
        {
            DFS_Recursive(G, i);
        }
    }
    return topoList;
}
 
void solve()
{
    int n, e;
    cin >> n >> e;
    vector < vector < int >> g(n + 1);
    marked.assign(n + 1, false);
 
    for(int i=0;i<e;i++)
    {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
 
    
    vector < int > topo = topologicalSort(g, n);
    reverse(all(topo));
    vector<int> pos(n + 1);
    for(int i=0;i<topo.size();i++) pos[topo[i]] = i;
    for (int a = 1; a <= n; a++){
        for (int b : g[a]){
            if (pos[a] >= pos[b]) {
            cout << "IMPOSSIBLE" << endl;
            return;
            }
        }
    }
    
    For(i, topo.size()) cout << topo[i] << " ";
}

// ===================== round trip =====================

vector<bool>m(100,false);
vector<int>parent;
int cycle_start=-1,cycle_end=-1;
bool dfs(vector<int> g[], int u, int par) {
    m[u] = true;
    for (int w : g[u]) {
        if (w == par) continue;
        if (m[w]){
            cycle_start=w; cycle_end=u;
            return true;
        }
        parent[w]=u;
        if (dfs(g, w, u)) return true;
    }
    return false;
}
bool cycle(vector<int> g[], int n) {
    for (int i = 1; i <= n; i++) {
        if (!m[i]) {
            if (dfs(g, i, -1)) return true;
        }
    }
    return false;
}
 
 
void solve()
{
    int n,e; cin>>n>>e;
	vector<int>g[n+1];
	m.assign(n+1,false);
	parent.assign(n+1,-1);
	for(int i=0;i<e;i++){
	    int a,b;
	    cin>>a>>b;
	    g[a].push_back(b);
	    g[b].push_back(a);
	}
	if(!cycle(g,n)){
	    cout<<"IMPOSSIBLE"<<endl;
	    return;
	}
	vector<int>path;
	path.push_back(cycle_start);
	for(int i=cycle_end;i!=cycle_start;i=parent[i]){
	    path.push_back(i);
	}
	path.push_back(cycle_start);
	cout<<path.size()<<endl;
	for(int p:path){
	    cout<<p<<" ";
	}
	        
}


// ===================== round trip II =====================

vector < vector < int >> g;
vector < int > col, par, cyc; 
bool dfs(int u) {
    col[u] = 1;
    for (int v: g[u]) {
        if (col[v] == 0) {
            par[v] = u;
            if (dfs(v)) return true;
        }
        else if (col[v] == 1) { 
            cyc.push_back(v);
            for (int x = u; x != v; x = par[x])
                cyc.push_back(x);
            cyc.push_back(v);
            reverse(all(cyc));
            return true;
        }
    }
    col[u] = 2;
    return false;
}

void solve() {
    int n, m;
    cin >> n >> m; 
    g.assign(n + 1, {});
    cyc.clear();
    col.assign(n + 1, 0);
    par.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    
    vector<int>path;
    int f=0;
    for (int i = 1; i <= n; i++) {
        if (col[i] == 0 && dfs(i)) {
            for(auto x : cyc) path.push_back(x);
            f=1; break;
        }
    }
    if(f){
        cout<<path.size()<<endl;
        for(int i=0;i<path.size();i++) cout<<path[i]<<" ";
        return;
    }
    cout << "IMPOSSIBLE" << endl;
}

// ===================== team building =====================
#include <bits/stdc++.h>
using namespace std;
 
#define int long long
#define endl "\n"
#define no "NO"
#define yes "YES"
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend() 
const int INF = 1e18;
const int MOD = 1e9 + 7;
 
vector<bool>m(100,false);
vector<int>c(100,-1);
 
bool biPartite(vector<int>g[],int n){
    queue<int>q;
    for(int i=1;i<=n;i++){
        if(c[i]==-1){
            c[i]=0; q.push(i);
            while(!q.empty()){
                int x=q.front(); q.pop();
                for(int w:g[x]){
                    if(c[w]==-1){
                        c[w]=1-c[x]; q.push(w);
                    }
                    else if(c[w]==c[x]) return false;
                }
            }
        }
    } 
    return true;
}
 
 
void solve()
{
    int n,e; cin>>n>>e;
    m.assign(n + 1, false);
    c.assign(n + 1, -1);
	vector<int>g[n+1];
	for(int i=0;i<e;i++){
	    int a,b;
	    cin>>a>>b;
	    g[a].push_back(b);
	    g[b].push_back(a);
	}
	if(!biPartite(g,n)){
	    cout<<"IMPOSSIBLE"<<endl;
	    return;
	}
	for(int i=1;i<=n;i++) cout<<c[i]+1<<" ";
	cout<<endl;
}
 
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t=1;
    //cin>>t;
    while(t--)
    {
        solve();
    }
        
}

