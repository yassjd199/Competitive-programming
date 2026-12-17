const int SQ = 174; // change based on n set to sqrt(n)+1;

struct query {
    int l, r, id;

    query(int _l, int _r, int _id) {
        l = _l, r = _r;
        id = _id;
    }

    bool operator <(const query &other) const {
        return make_pair(l / SQ, r) < make_pair(other.l / SQ, other.r);
        // if(l/SQ==other.l/SQ) return r<other.r;
        // return l/SQ<other.l/SQ;
    }
};

ll n, a[N], ans[N], q, res;
ll fr[N];
// unordered_map<ll,ll> fr;
vector<query> Q;

void add(ll i) {
    if (!fr[a[i]]) res++;
    fr[a[i]]++;
}

void rem(ll i) {
    if (fr[a[i]] == 1) res--;
    fr[a[i]]--;
}

void work() {
    sort(all(Q));
    ll L = 0, R = -1;
    for (auto el : Q) {
        int l = el.l, r = el.r;
        while (l > L) rem(L++);
        while (l < L) add(--L);
        while (R < r) add(++R);
        while (r < R) rem(R--);
        ans[el.id] = res;
    }
}
