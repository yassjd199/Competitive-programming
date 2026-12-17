struct Compressor {
    vector<ll>init;
    void compress(vector<ll>& v) {
        sort(v.begin( ) , v.end( ));
        v.erase(unique(v.begin( ) , v.end( )) , v.end( ));
    }
    Compressor(vector<ll>& v) {
        init = v;
        compress(init);
    }
    int index(ll val) {
        return lower_bound(init.begin( ) , init.end( ) , val) - init.begin( );
    }
    ll initVal(int idx) {
        return init[idx];
    }
};




void compress(vector<ll>& a , int start = 0) {
    int n = a.size( );
    vector<pair<ll , ll>>pairs(n);
    for (int i = 0; i < n; i++) {
        pairs[i] = { a[i],i };
    }
    sort(pairs.begin( ) , pairs.end( ));
    int nxt = start;
    for (int i = 0; i < n; i++) {
        if (i > 0 && pairs[i - 1].first != pairs[i].first) {
            nxt++;
        }
        a[pairs[i].second] = nxt;
    }
}
