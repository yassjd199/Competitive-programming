
ll st[4 * N];
ll merg(ll l, ll r) {
    return l + r;
}

void build(int cur = 0, int s = 0, int e = n - 1) {
    if (s == e) {
        st[cur] = v[s];
        return;
    }
    int m = (s + e) >> 1;
    build(2 * cur + 1, s, m);
    build(2 * cur + 2, m + 1, e);
    st[cur] = merg(st[2 * cur + 1], st[2 * cur + 2]);
}

void upd(int pos, ll val, int cur = 0, int s = 0, int e =  n - 1) {
    if (s == e) {
        st[cur] = val;
        return;
    }
    int m = (s + e) >> 1;
    (pos <= m) ? upd(pos, val, 2 * cur + 1, s, m) : upd(pos, val, 2 * cur + 2, m + 1, e);
    st[cur] = merg(st[2 * cur + 1], st[2 * cur + 2]);
}

ll query(int l, int r, int cur = 0, int s = 0, int e = n - 1) {
    if (e < l || s > r) return 0ll;
    if (s >= l && e <= r) {
        return st[cur];
    }
    int m = (s + e) >> 1;
    return merg(query(l, r, 2 * cur + 1, s, m), query(l, r, 2 * cur + 2, m + 1, e));
}

struct SegmentTree {
    int n;
    vector<ll> st;

    SegmentTree() {
        n = 0;
    }

    SegmentTree(int _n) {
        init(_n);
    }

    SegmentTree(const vector<ll>& a) {
        build(a);
    }

    ll neutral() {
        return 0ll;
    }

    ll merge(ll l, ll r) {
        return l + r;
    }

    void init(int _n) {
        n = _n;
        st.assign(4 * n, neutral());
    }

    void build(const vector<ll>& a) {
        init((int)a.size());
        build(0, 0, n - 1, a);
    }

    void build(int cur, int s, int e, const vector<ll>& a) {
        if (s == e) {
            st[cur] = a[s];
            return;
        }
        int m = (s + e) >> 1;
        build(2 * cur + 1, s, m, a);
        build(2 * cur + 2, m + 1, e, a);
        st[cur] = merge(st[2 * cur + 1], st[2 * cur + 2]);
    }

    void update(int pos, ll val) {
        update(pos, val, 0, 0, n - 1);
    }

    void update(int pos, ll val, int cur, int s, int e) {
        if (s == e) {
            st[cur] = val;
            return;
        }
        int m = (s + e) >> 1;
        if (pos <= m) update(pos, val, 2 * cur + 1, s, m);
        else update(pos, val, 2 * cur + 2, m + 1, e);
        st[cur] = merge(st[2 * cur + 1], st[2 * cur + 2]);
    }

    ll query(int l, int r) {
        return query(l, r, 0, 0, n - 1);
    }

    ll query(int l, int r, int cur, int s, int e) {
        if (e < l || s > r) return neutral();
        if (l <= s && e <= r) return st[cur];
        int m = (s + e) >> 1;
        return merge(query(l, r, 2 * cur + 1, s, m), query(l, r, 2 * cur + 2, m + 1, e));
    }
};
