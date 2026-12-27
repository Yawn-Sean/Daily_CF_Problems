#include<bits/stdc++.h>
using namespace std;

#define mod 1000000007
#define int long long

int n,m,k;

inline int calc( int X ){
	// int t = 0;
	// for( int i = 0 ; i <= X ; i ++ ) t += min( i + k - 1 , X ) - max( i - k + 1 , 0ll ) + 1;
	// return t;
	int L1 = X < k ? 0 : ( X - k + 1 ) * ( X - k + 2 ) / 2; L1 %= mod;
	L1 = ( ( X + 1 ) * X % mod - L1 + mod ) % mod; L1 %= mod;
	int L2 = X < k ? 0 : ( X - k + 1 ) * ( X - k + 2 ) / 2; L2 %= mod;
	return ( L1 - L2 + X + 1 + mod ) % mod;
}

inline void solve(){
	scanf("%lld%lld%lld",&n,&m,&k);
	int A = n - k,B = m - k;
	int res = calc( A ) * calc( B ) % mod;
	int res2 = ( A + 1 ) * ( B + 1 ) % mod;
	printf("%lld\n",( res2 * res2 % mod - res + mod ) % mod);
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}