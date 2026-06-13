#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

// https://codeforces.com/contest/366/problem/C


#define ll long long
#define INF 1000000000
#define MOD 1000000007
#define EPS 1e-9

#define min(a,b) ((a) < (b) ? (a) : (b))
#define max(a,b) ((a) > (b) ? (a) : (b))

#define swap(a,b) do { int _t = (a); (a) = (b); (b) = _t; } while (0)

int dx4[4] = {0, 0, -1, 1};
int dy4[4] = {-1, 1, 0, 0};

int cmp_int(const void *a, const void *b) {return (*(int*)a - *(int*)b);}

int lower_bound(int *a, int n, int x) { int l=0,r=n; while(l<r){int m=(l+r)>>1; a[m]<x?(l=m+1):(r=m);} return l; }

int upper_bound(int *a, int n, int x) { int l=0,r=n; while(l<r){int m=(l+r)>>1; a[m]<=x?(l=m+1):(r=m);} return l; }

int n, k , A[101] ,B[101] ,dp[101][60001] ; 



int Solve(int i , int diff ){
    if(i>=n){
        return diff == 20000 ? 0:-100000 ; 
    }

    int ret = dp[i][diff] ; 
    if(~ret) return ret ; 
    ret = -10000 ; 
    ret = max(ret  , Solve(i+1,diff)) ;
    ret = max(ret , A[i]+Solve(i+1,diff+ A[i] - k*B[i]));
    return dp[i][diff] = ret ; 
}

void testcase() {

    scanf("%d %d",&n , &k) ; 
    memset(dp, -1 , sizeof(dp)) ; 
    for(int i = 0 ; i <n;i++){
        scanf("%d",&A[i]) ; 
    }
    for(int i = 0 ; i <n;i++){
        scanf("%d",&B[i]) ; 
    }

    int ans = Solve(0 , 20000);
    if(ans<=0) ans = -1 ; 
    printf("%d",ans)  ; 
}

int main(void) {
    clock_t start = clock();

    int t = 1;
    while (t--) {
        testcase();
    }

    fprintf(stderr, "%.3f\n",
        (double)(clock() - start) / CLOCKS_PER_SEC);
    return 0;
}
