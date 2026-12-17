#include <stdio.h>
#include <stdlib.h>

//https://codeforces.com/contest/1133/problem/E 

#define MAXN 5002

int n , k;
int A[MAXN];
int nxt[MAXN];
int dp[MAXN][MAXN];

int max(int a , int b) {
    return a > b ? a : b;
}

int Solve(int i , int p) {
    if (p <= 0) return 0;
    if (i >= n) return 0;

    int* ret = &dp[i][p];
    if (*ret != -1) return *ret;

    *ret = Solve(i + 1 , p);
    *ret = max(*ret , (nxt[i] - i + 1) + Solve(nxt[i] + 1 , p - 1));

    return *ret;
}

int upper_pos(int idx) {
    int l = idx , r = n - 1 , ans = idx;
    int val = A[idx] + 5;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (A[mid] <= val) {
            ans = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    return ans;
}

int cmp(const void* a , const void* b) {
    return (*(int*) a - *(int*) b);
}

int main() {
    scanf("%d %d" , &n , &k);
    for (int i = 0; i < n; i++) {
        scanf("%d" , &A[i]);
    }

    qsort(A , n , sizeof(int) , cmp);

    for (int i = 0; i < n; i++) {
        nxt[i] = upper_pos(i);
    }

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            dp[i][j] = -1;
        }
    }

    printf("%d\n" , Solve(0 , k));
    return 0;
}
