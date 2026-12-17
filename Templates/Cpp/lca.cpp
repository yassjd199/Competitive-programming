ll depth[N] , p[N][M] , mx[N][M] , mn[N][M];

void dfs(int cur , int par = 0 , ll mxdis = -1e17 , ll mndis = 1e17) {
    depth[cur] = depth[par] + 1;
    p[cur][0] = par;
    mx[cur][0] = mxdis;
    mn[cur][0] = mndis;
    for (int i = 1; i < M; i++) {
        p[cur][i] = p[p[cur][i - 1]][i - 1];
        mx[cur][i] = max(mx[cur][i - 1] , mx[p[cur][i - 1]][i - 1]);
        mn[cur][i] = min(mn[cur][i - 1] , mn[p[cur][i - 1]][i - 1]);
    }
    for (auto node : adj[cur])
        if (node.f != par) dfs(node.f , cur , node.s , node.s);
}

int LCA(int a , int b) {
    if (depth[a] < depth[b]) swap(a , b);
    int k = depth[a] - depth[b];
    for (int i = M - 1; i >= 0; i--) {
        if (k & (1 << i))
            a = p[a][i];
    }
    if (a == b) return a;
    for (int i = M - 1; i >= 0; i--) {
        if (p[a][i] != p[b][i]) {
            a = p[a][i];
            b = p[b][i];
        }
    }
    return p[a][0];
}

ll max_dis(ll a , ll b) {
    ll res = -1e17;

    if (depth[a] < depth[b]) swap(a , b);
    int k = depth[a] - depth[b];
    for (int i = M - 1; i >= 0; i--) {
        if (k & (1 << i)) {
            res = max(res , mx[a][i]);
            a = p[a][i];
        }
    }
    if (a == b) return res;
    for (int i = M - 1; i >= 0; i--) {
        if (p[a][i] != p[b][i]) {
            res = max(res , mx[a][i]);
            res = max(res , mx[b][i]);
            a = p[a][i];
            b = p[b][i];
        }
    }
    res = max(res , mx[a][0]);
    res = max(res , mx[b][0]);
    return res;
}
ll min_dis(ll a , ll b) {
    ll res = 1e17;

    if (depth[a] < depth[b]) swap(a , b);
    int k = depth[a] - depth[b];
    for (int i = M - 1; i >= 0; i--) {
        if (k & (1 << i)) {
            res = min(res , mn[a][i]);
            a = p[a][i];
        }
    }
    if (a == b) return res;
    for (int i = M - 1; i >= 0; i--) {
        if (p[a][i] != p[b][i]) {
            res = min(res , mn[a][i]);
            res = min(res , mn[b][i]);
            a = p[a][i];
            b = p[b][i];
        }
    }
    res = min(res , mn[a][0]);
    res = min(res , mn[b][0]);

    return res;
}

/////////// just LCA
int p[N][M] , depth[N];
void dfs(int cur , int par) {
    p[cur][0] = par;
    depth[cur] = 1 + depth[par];
    for (int i = 1; i < M; i++) {
        p[cur][i] = p[p[cur][i - 1]][i - 1];
    }
    for (auto nd : adj[cur]) {
        if (nd != par) dfs(nd , cur);
    }
}

int LCA(int a , int b) {
    if (depth[a] < depth[b]) swap(a , b);
    int k = depth[a] - depth[b];

    // go to the same level
    for (int i = M - 1; i >= 0; i--) {
        if (k & (1 << i)) a = p[a][i];
    }
    if (a == b) return a;
    for (int i = M - 1; i >= 0; i--) {
        if (p[a][i] != p[b][i]) {
            a = p[a][i];
            b = p[b][i];
        }
    }
    return p[a][0];
}

int DIS(int a , int b) { // distance between a and b ;
    return depth[a] + depth[b] - 2 * depth[LCA(a , b)];
}
int getkth(int x , int k) {
    // parent of the root is 0 , this implementation returns -1 for this case
    if (k > DIS(x , 1)) return -1;
    for (int i = M - 1; i >= 0; i--) {
        if (k & (1 << i)) x = p[x][i];
    }
    return !x ? -1 : x;
}

bool isAncestor(int parent , int child) {
    return LCA(parent , child) == parent;
}
