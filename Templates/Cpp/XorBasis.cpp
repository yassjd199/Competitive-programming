

#include <bits/stdc++.h>

using namespace std;



struct XorBasis {
    int LG;                   // bit width
    int rank;                 // number of independent vectors
    int n;                    // total inserted elements (for repetition counts)
    vector<int> basis;        // basis[i] = vector with leading bit i

    XorBasis(int _LG = 20) : LG(_LG) , rank(0) , n(0) , basis(_LG , 0) {
    }

    inline bool bit(int x , int i) const {
        return (x >> i) & 1;
    }

    // reset basis
    void reset() {
        fill(basis.begin() , basis.end() , 0);
        rank = 0;
        n = 0;
    }

    // add x to the basis
    void add(int x) {
        ++n;
        for (int i = LG - 1; i >= 0; --i) {
            if (!bit(x , i)) continue;

            if (!basis[i]) {
                basis[i] = x;
                ++rank;
                return;
            }
            x ^= basis[i];
        }
    }

    // maximum XOR from all subsets
    int maxXor() const {
        int ans = 0;
        for (int i = LG - 1; i >= 0; --i)
            ans = max(ans , ans ^ basis[i]);
        return ans;
    }

    // minimum XOR from all subsets
    int minXor() const {
        int ans = 0;
        for (int i = LG - 1; i >= 0; --i)
            ans = min(ans , ans ^ basis[i]);
        return ans;
    }

    // number of distinct XORs
    long long distinctCount() const {
        return 1LL << rank;
    }

    // k-th distinct XOR (1-indexed)
    int kthDistinct(long long k) const {
        if (k > (1LL << rank)) return -1;

        int ans = 0;
        int rem = rank;

        for (int i = LG - 1; i >= 0; --i) {
            if (!basis[i]) continue;
            --rem;

            long long block = 1LL << rem;
            if ((ans >> i) & 1) {
                if (block >= k) ans ^= basis[i];
                else k -= block;
            }
            else {
                if (block < k) {
                    k -= block;
                    ans ^= basis[i];
                }
            }
        }
        return ans;
    }

    // k-th XOR with repetition (1-indexed)
    long long kthWithReps(long long k) const {
        long long repeat = 1LL << (n - rank);
        long long dk = (k + repeat - 1) / repeat;
        return kthDistinct(dk);
    }

    // minimize XOR with a given x (xor with basis to get minimal)
    int minimize(int x) const {
        for (int i = LG - 1; i >= 0; --i)
            x = min(x , x ^ basis[i]);
        return x;
    }

    // maximize XOR with a given x (xor with basis to get maximal)
    int maximize(int x) const {
        for (int i = LG - 1; i >= 0; --i)
            x = max(x , x ^ basis[i]);
        return x;
    }

    // check if x is reachable by XORing some subset
    bool can(int x) const {
        for (int i = LG - 1; i >= 0; --i)
            if (basis[i] && bit(x , i))
                x ^= basis[i];
        return x == 0;
    }
};
