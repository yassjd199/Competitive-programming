struct node {
    int nxt[2];
    int fr[2];
    node( ) {
        nxt[0] = nxt[1] = 0;
        fr[0] = fr[1] = 0;
    }
};

struct Trie {

    vector<node> T;
    int LEN;
    Trie(int _LEN) {
        T.resize(1);
        LEN = _LEN;
    }

    void insert(ll x) {
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].nxt[BIT]) {
                T[cur].nxt[BIT] = T.size( );
                T.emplace_back( );
            }
            T[cur].fr[BIT]++;
            cur = T[cur].nxt[BIT];
        }
    }

    void erase(ll x) {
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].nxt[BIT]) {
                return;
            }
            T[cur].fr[BIT]--;
            cur = T[cur].nxt[BIT];
        }
    }

    ll maxXor(ll x) {
        ll ret = 0ll;
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].fr[BIT ^ 1]) {
                cur = T[cur].nxt[BIT];
            }
            else {
                cur = T[cur].nxt[BIT ^ 1];
                ret |= (1LL << i);
            }
        }

        return ret;
    }
    ll minXor(ll x) {
        ll ret = 0ll;
        int cur = 0;
        for (int i = LEN; i >= 0; i--) {
            int BIT = (x >> i) & 1;
            if (!T[cur].fr[BIT]) {
                cur = T[cur].nxt[BIT ^ 1];
                ret |= (1LL << i);
            }
            else {
                cur = T[cur].nxt[BIT];
            }
        }

        return ret;
    }
};
