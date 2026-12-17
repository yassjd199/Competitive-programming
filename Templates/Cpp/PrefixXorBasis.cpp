#include <bits/stdc++.h>
using namespace std;



// range ops are 1 based.
struct PrefixXorBasis {
    int LG;
    int n;   // number of elements (1-based indexing)
    vector<vector<int>> basis;
    vector<vector<int>> lastPos;

    PrefixXorBasis(int maxN , int _LG = 20) : LG(_LG) , n(0) {
        basis.assign(maxN + 1 , vector<int>(LG , 0));
        lastPos.assign(maxN + 1 , vector<int>(LG , -1));
    }

    inline bool bit(int x , int i) const {
        return (x >> i) & 1;
    }

    // push next value (stored at index n+1)
    void push(int x) {
        ++n;
        int idx = n;

        // copy previous prefix
        basis[n] = basis[n - 1];
        lastPos[n] = lastPos[n - 1];

        // insert x
        for (int i = LG - 1; i >= 0; --i) {
            if (!bit(x , i)) continue;

            if (lastPos[n][i] < idx) {
                swap(basis[n][i] , x);
                swap(lastPos[n][i] , idx);
            }

            x ^= basis[n][i];
            if (x == 0) return;
        }
    }

    // max XOR in [l, r]
    int maxXor(int l , int r) const {
        int ans = 0;
        for (int i = LG - 1; i >= 0; --i) {
            if (!basis[r][i]) continue;
            if (lastPos[r][i] < l) continue;
            ans = max(ans , ans ^ basis[r][i]);
        }
        return ans;
    }

    // min XOR in [l, r]
    int minXor(int l , int r) const {
        int ans = 0;
        for (int i = LG - 1; i >= 0; --i) {
            if (!basis[r][i]) continue;
            if (lastPos[r][i] < l) continue;
            ans = min(ans , ans ^ basis[r][i]);
        }
        return ans;
    }

    // number of distinct XORs in prefix [1..r]
    long long distinctCount(int r) const {
        int rank = 0;
        for (int i = 0; i < LG; ++i)
            if (basis[r][i]) ++rank;
        return 1LL << rank;
    }

    // k-th distinct XOR in prefix [1..r]
    int kthDistinct(int r , long long k) const {
        int rank = 0;
        for (int i = 0; i < LG; ++i)
            if (basis[r][i]) ++rank;

        if (k > (1LL << rank)) return -1;

        int ans = 0 , rem = rank;
        for (int i = LG - 1; i >= 0; --i) {
            if (!basis[r][i]) continue;
            --rem;

            long long block = 1LL << rem;
            if ((ans >> i) & 1) {
                if (block >= k) ans ^= basis[r][i];
                else k -= block;
            }
            else {
                if (block < k) {
                    k -= block;
                    ans ^= basis[r][i];
                }
            }
        }
        return ans;
    }

    // k-th XOR (with repetition) in prefix [1..r]
    long long kth(int r , long long k) const {
        int rank = 0;
        for (int i = 0; i < LG; ++i)
            if (basis[r][i]) ++rank;

        long long repeat = 1LL << (r - rank);
        long long dk = (k + repeat - 1) / repeat;
        return kthDistinct(r , dk);
    }
};
