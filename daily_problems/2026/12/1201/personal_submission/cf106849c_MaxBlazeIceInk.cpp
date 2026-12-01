#include<bits/stdc++.h>
using namespace std;

#define MAXN 4005
#define mod 998244353

int R,C,U,L,dp[MAXN][MAXN],fac[MAXN * MAXN],inv[MAXN * MAXN],ifac[MAXN * MAXN];

inline void chkadd( int &x , int k ){ x += k; if( x >= mod ) x -= mod; }

inline int CC( int n , int m ){ return 1ll * fac[n] * ifac[m] % mod * ifac[n - m] % mod; }

signed main(){
	fac[0] = inv[1] = ifac[0] = 1;
	for( int i = 1 ; i < MAXN * MAXN ; i ++ ) fac[i] = 1ll * fac[i - 1] * i % mod;
	for( int i = 2 ; i < MAXN * MAXN ; i ++ ) inv[i] = 1ll * ( mod - mod / i ) * inv[mod % i] % mod;
	for( int i = 1 ; i < MAXN * MAXN ; i ++ ) ifac[i] = 1ll * ifac[i - 1] * inv[i] % mod;
	scanf("%d%d%d%d",&R,&C,&U,&L);
	dp[0][0] = 1;
	for( int i = 0 ; i <= R + U ; i ++ ){
		for( int j = 0 ; j <= i ; j ++ ){
			if( j < i ) chkadd( dp[i][j + 1] , dp[i][j] );
		}
		for( int j = 0 ; j <= i ; j ++ )
			if( i + 1 - j < R )
				chkadd( dp[i + 1][j] , dp[i][j] );
	}
	int ans1 = dp[R - 1 + U][U];
	memset( dp , 0 , sizeof( dp ) );
	dp[0][0] = 1;
	for( int i = 0 ; i <= L + C ; i ++ ){
		for( int j = 0 ; j <= i ; j ++ ){
			if( j < i ) chkadd( dp[i][j + 1] , dp[i][j] );
		}
		for( int j = 0 ; j <= i ; j ++ )
			if( i + 1 - j < C )
				chkadd( dp[i + 1][j] , dp[i][j] );
	}
	int ans2 = dp[L - 1 + C][L];
	// cerr << ans1 << " " << ans2 << "\n";
	// cerr << CC( R + U + U + C + L + L , R + C ) << "\n";
	printf("%lld\n",1ll * CC( R - 1 + U + U + C - 1 + L + L , R - 1 + U + U ) * ans1 % mod * ans2 % mod);
	return 0;
}