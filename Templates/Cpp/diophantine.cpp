
/*
    corner case :
        a=b=0;
        if(c==0) then the equation has infinite number of solutions
        else has no soluions
*/

ll extended_gcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll d = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

bool find_any_solution(ll a, ll b, ll c, ll &x0, ll &y0, ll &g) {
    g = extended_gcd(abs(a), abs(b), x0, y0);
    if (c % g) {
        return false;
    }

    x0 *= c / g;
    y0 *= c / g;
    if (a < 0) x0 = -x0;
    if (b < 0) y0 = -y0;
    return true;
}



void shift_solution(ll &x, ll &y, ll a, ll b, ll cnt) {
    x += cnt * b;
    y -= cnt * a;
}
// count number of solutions in range [minx , maxx] , [miny, maxy];
ll count_solutions(ll a, ll b, ll c, ll minx, ll maxx, ll miny, ll maxy) {
    ll x, y, g;
    if (!find_any_solution(a, b, c, x, y, g))
        return 0;
    a /= g;
    b /= g;

    ll sign_a = a > 0 ? +1 : -1;
    ll sign_b = b > 0 ? +1 : -1;

    shift_solution(x, y, a, b, (minx - x) / b);
    if (x < minx)
        shift_solution(x, y, a, b, sign_b);
    if (x > maxx)
        return 0;
    ll lx1 = x;

    shift_solution(x, y, a, b, (maxx - x) / b);
    if (x > maxx)
        shift_solution(x, y, a, b, -sign_b);
    ll rx1 = x;

    shift_solution(x, y, a, b, -(miny - y) / a);
    if (y < miny)
        shift_solution(x, y, a, b, -sign_a);
    if (y > maxy)
        return 0;
    ll lx2 = x;

    shift_solution(x, y, a, b, -(maxy - y) / a);
    if (y > maxy)
        shift_solution(x, y, a, b, sign_a);
    ll rx2 = x;

    if (lx2 > rx2)
        swap(lx2, rx2);
    ll lx = max(lx1, lx2);
    ll rx = min(rx1, rx2);

    if (lx > rx)
        return 0;
    return (rx - lx) / abs(b) + 1;
}


// Find a solution minimizing x + y inside the given bounds.
// Returns false if there is no bounded solution; otherwise writes x and y.
bool min_sum_solution(ll a, ll b, ll c,
                      ll minx, ll maxx, ll miny, ll maxy,
                      ll& bestx, ll& besty) {
    ll x, y, g;
    if (!find_any_solution(a, b, c, x, y, g))
        return false;

    a /= g;
    b /= g;
    // All solutions are (x + k*b, y - k*a). Their sum changes by
    // k*(b-a), so the minimum over the bounded feasible interval is at
    // one endpoint (or every solution ties when a == b).
    if (a == 0 || b == 0) {
        // The range-counting helper has divisions by a and b; handle
        // degenerate coefficients directly by selecting smallest feasible values.
        if (a == 0) {
            if (c % b != 0) return false;
            y = c / b;
            if (y < miny || y > maxy) return false;
            besty = y;
            bestx = minx;
            return true;
        }
        if (c % a != 0) return false;
        x = c / a;
        if (x < minx || x > maxx) return false;
        bestx = x;
        besty = miny;
        return true;
    }

    // Obtain a feasible point and its interval in k using the same
    // constraints as count_solutions; choose the endpoint minimizing sum.
    ll kmin = LLONG_MIN / 4, kmax = LLONG_MAX / 4;
    auto constrain = [&](ll v, ll step, ll lo, ll hi) {
        if (step > 0) {
            kmin = max(kmin, (lo - v + step - 1) / step);
            kmax = min(kmax, (hi - v) / step);
        } else {
            step = -step;
            kmin = max(kmin, (v - hi + step - 1) / step);
            kmax = min(kmax, (v - lo) / step);
        }
    };
    constrain(x, b, minx, maxx);
    constrain(y, -a, miny, maxy);
    if (kmin > kmax) return false;

    ll k = (b - a > 0 ? kmin : (b - a < 0 ? kmax : kmin));
    bestx = x + k * b;
    besty = y - k * a;
    return true;
}
