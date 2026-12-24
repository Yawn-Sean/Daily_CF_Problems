#include<bits/stdc++.h>
using namespace std;

#define int long long
#define mod 1000000007
#define MAXN 200005

int n,prer[MAXN],prel[MAXN],p2[MAXN];
char s[MAXN];

inline void solve(){
	scanf("%lld%s",&n,s + 1);
	if( n == 1 ){ puts("1"); return; }
	for( int i = 1 ; i <= n ; i ++ ) prer[i] = prer[i - 1] + ( s[i] == 'R' ),prel[i] = prel[i - 1] + ( s[i] == 'L' ); 
	int ans = 0;
	for( int i = n , cr = 0 ; i >= 2 ; i -- ){
		if( s[i] == 'R' ){
			int cntl = prel[n] - prel[i - 2];
			ans = ( ans + p2[cr] * ( ( p2[cntl] - 1 + mod ) % mod ) % mod * p2[prel[i - 2]] % mod ) % mod;
			cr ++;
			// cerr << ans << "\n";
		}	
	}
	if( s[1] == 'R' ) ans = ( ans + p2[n - 1] ) % mod;
	if( s[n] == 'L' ) ans = ( ans + p2[prel[n] - 1] ) % mod;
	printf("%lld\n",ans);
}

signed main(){
	p2[0] = 1;
	for( int i = 1 ; i < MAXN ; i ++ ) p2[i] = p2[i - 1] * 2 % mod;
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}