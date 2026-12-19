#include<bits/stdc++.h>
using namespace std;

#define MAXN 2005
#define mod 998244353

int n,k,p[MAXN],r[MAXN],vis[MAXN],big[MAXN],inv[MAXN],pos[MAXN],f[2];

inline int Solve( int K ){
	if( K == -1 ) return 0;
	int ans = 0;
	for( int i = 1 ; i <= n ; i ++ ){
		//i 是首个不同的位置
		//现在若从小到大安排元素，每个元素轮到自己时剩余位置数量是确定的
		for( int v = n , tmp = 0 ; v >= 1 ; v -- )
			if( !vis[v] ) big[v] = tmp,tmp ++;
		//做一个 dp，状态维护关键位置有没有被放
		f[0] = 1,f[1] = 0;
		for( int v = 1 ; v <= n ; v ++ ){
			if( vis[v] ) continue;
			//可用位置数量
			if( K - r[v] < 0 ) pos[v] = 0;
			else if( K - r[v] < big[v] ) pos[v] = K - r[v] + 1;
			else pos[v] = big[v] + 1;
			int tmp0 = f[0],tmp1 = f[1]; f[0] = f[1] = 0;
			//钦定自己不放在关键位置，可行位置数 -1
			f[0] = ( f[0] + 1ll * max( 0 , pos[v] - 1 ) * tmp0 % mod ) % mod;
			//但是如果之前放过就不用
			f[1] = ( f[1] + 1ll * pos[v] * tmp1 % mod ) % mod;
			//钦定放
			if( v < p[i] )
				//至少有一个可行位置才能放在这里
				f[1] = ( f[1] + ( pos[v] > 0 ) * tmp0 ) % mod;
		}
		ans = ( ans + f[1] ) % mod;
		for( int j = 1 ; j < p[i] ; j ++ ) r[j] ++;
		vis[p[i]] = 1;
		if( r[p[i]] > K ) break;
	}
	for( int i = 1 ; i <= n ; i ++ ) vis[i] = big[i] = r[i] = 0;
	return ans;
}

inline void solve(){
	scanf("%d%d",&n,&k);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&p[i]);
	printf("%d\n",( Solve( k ) - Solve( k - 1 ) + mod ) % mod);
}

signed main(){
	inv[1] = 1;
	for( int i = 2 ; i < MAXN ; i ++ ) inv[i] = 1ll * ( mod - mod / i ) * inv[mod % i] % mod;
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}