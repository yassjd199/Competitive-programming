/**
 * Author: yassjd199
 * https://codeforces.com/contest/1411/problem/B
 *
 */

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

#ifndef ONLINE_JUDGE
#include "debugTemplate.h"
#define dbg(...)                                            \
    std::cerr << __DEBUG_UTIL__::outer << __LINE__ << ": [", \
        __DEBUG_UTIL__::printer(#__VA_ARGS__, __VA_ARGS__)
#define dbgArr(...)                                         \
    std::cerr << __DEBUG_UTIL__::outer << __LINE__ << ": [", \
        __DEBUG_UTIL__::printer(#__VA_ARGS__, __VA_ARGS__)
#else
#define dbg(...)
#define dbgArr(...)
#endif

using namespace __gnu_pbds;
using namespace std;
typedef pair<int,int> pii; typedef pair<long long,long long> pll; typedef vector<int> vii; typedef vector<long long> vll;
double eps = std::numeric_limits<double>::epsilon();
#define f first
#define s second
#define pb push_back
#define endl '\n'
#define ll long long int
#define ull unsigned long long int
const int dx[4] = {0,0,-1,1}, dy[4] = {-1,1,0,0};
const int N = 1e6 + 1, M = 30, MOD = 1e9 + 7;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
template <typename T>
using Set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <typename K, typename V>
using Map = tree<K, V, less<K>, rb_tree_tag, tree_order_statistics_node_update>;


void testcase() {
    ll n ;cin>>n ; 
    for(;;n++){
        ll x  = n ;
        bool ok = 1 ; 
        while(x){
            if((x%10) && n%(x%10)){
                ok = 0 ; 
                break  ; 
            }
            x/=10 ; 
        }
        if(ok){
            cout<<n<<endl;
            return  ;
        }
    }    
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int _ = 1;
    cin >> _;

    clock_t z = clock();
    while (_--) {
        testcase();
    }

    cerr << endl << "Run Time: " << ((double)(clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}

/*   /\_/\
 *   (= ._.)
 *   / >  \>
 */  