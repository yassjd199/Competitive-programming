vii adj[N];
int n, a[N];
int Tin[N], Tout[N], t=-1; // the range of node u is {l=Tin[u] , r=Tout[u]}
vll order; // stores the values based on the nodes order ;

void dfs(int cur, int par) {
    order.emplace_back(a[cur - 1]);
    Tin[cur] = ++t;
    //Tin[cur]=t++;
    //order.emplace_back(a[cur - 1]); // for working with prefixes

    for (auto nd : adj[cur]) {
        if (nd != par) dfs(nd, cur);
    }
    Tout[cur] = t;
    //Tout[cur] = t++;
    //order.emplace_back(-a[cur - 1]);
}


// dont forget to set t ot -1;
