ll gcd(ll a , ll b) {
    return (b == 0) ? a : gcd(b , a % b);
}

ll lcm(ll a , ll b) {
    return a * (b / gcd(a , b));
}

int add(int a , int b , int mod = MOD) {
    b = (b + mod) % mod;
    return (a + b) % mod;
}

int mul(int a , int b , int mod = MOD) {
    return 1LL * a * b % mod;
}


ll mod_exp(ll b , ll p , ll m = MOD) {
    ll x = 1;
    while (p) {
        if (p & 1)
            x = (x * b) % m;
        b = (b * b) % m;
        p = p >> 1;
    }
    return x;
}

ll invFermat(ll a , ll p) {
    return mod_exp(a , p - 2 , p);
}

ll extended_gcd(ll a , ll b , ll& x , ll& y) {
    /*
    this implementation,gives a solution such that |x|+|y| is minimal and x<=y

    */
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1 , y1;
    ll d = extended_gcd(b , a % b , x1 , y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

ll exp(ll b , ll p) {
    ll x = 1;
    while (p) {
        if (p & 1)
            x = (x * b);
        b = (b * b);
        p = p >> 1;
    }
    return x;
}
