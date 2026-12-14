#include<bits/stdc++.h>
using namespace std;

#define MAXN 205

int n,L[MAXN],R[MAXN],dp[MAXN][MAXN];

inline void solve(){
	scanf("%d",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d%d",&L[i],&R[i]);
	for( int i = 1 ; i <= 2 * n ; i ++ )
		for( int j = 1 ; j <= 2 * n ; j ++ ) dp[i][j] = 0;
	for( int i = n ; i >= 1 ; i -- ){
		for( int len = 2 * n ; len >= 1 ; len -- ){
			for( int l = 1 ; l + len - 1 <= 2 * n ; l ++ ){
				int r = l + len - 1;
				if( l <= L[i] && R[i] <= r ){
					for( int k = L[i] ; k <= R[i] ; k ++ ){
						dp[l][r] = max( dp[l][r] , dp[l][k - 1] + dp[k + 1][r] + 1 );
					}
				}
			}
		}
	}
	printf("%d\n",dp[1][2 * n]);
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}