ll st[4 * N], lz[4 * N];
bool hasLz[4 * N];
ll a[N];
int n;
ll merg(ll l, ll r) {
    return l + r;
}

void push(int cur, int s, int e) {
    if (hasLz[cur]) {
        st[cur] = ((e - s + 1) * lz[cur]);
        if (s != e) {
            lz[2 * cur + 1] = lz[cur];
            lz[2 * cur + 2] = lz[cur];
            hasLz[2 * cur + 1] = true;
            hasLz[2 * cur + 2] = true;
        }
        hasLz[cur] = false;
    }
}

void build(int cur = 0, int s = 0, int e = n - 1) {
    lz[cur] = 0ll;
    hasLz[cur] = false;
    if (s == e) {
        st[cur] = a[s];
        return;
    }
    int m = (s + e) >> 1;
    build(2 * cur + 1, s, m);
    build(2 * cur + 2, m + 1, e);
    st[cur] = merg(st[2 * cur + 1], st[2 * cur + 2]);
}

void upd_rng(int l, int r, ll val, int cur = 0, int s = 0, int e = n - 1) {
    push(cur, s, e);
    if (e < l || r < s) return;
    if (l <= s && e <= r) {
        lz[cur] = val;
        hasLz[cur] = true;
        push(cur, s, e);
        return;
    }
    int m = (s + e) >> 1;
    upd_rng(l, r, val, 2 * cur + 1, s, m);
    upd_rng(l, r, val, 2 * cur + 2, m + 1, e);
    st[cur] = merg(st[2 * cur + 1], st[2 * cur + 2]);
}

ll query(int l, int r, int cur = 0, int s = 0, int e = n - 1) {
    if (e < l || s > r) return 0ll;
    push(cur, s, e);
    if (s >= l && e <= r) {
        return st[cur];
    }
    int m = (s + e) >> 1;
    return merg(query(l, r, 2 * cur + 1, s, m), query(l, r, 2 * cur + 2, m + 1, e));
}
