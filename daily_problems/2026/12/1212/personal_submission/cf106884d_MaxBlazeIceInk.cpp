#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 1000005

int n,k,a[MAXN],cnt[MAXN],f[MAXN];

inline void solve(){
	scanf("%lld%lld",&n,&k);
	for( int i = 1 ; i <= n ; i ++ ){
		scanf("%lld",&a[i]);
		if( a[i] <= k ) cnt[a[i]] ++;
	}
	f[1] = 1;
	for( int i = 2 ; i <= k ; i ++ ){
		int v = 1;
		for( int j = 1 ; j <= cnt[i] ; j ++ ){
			v *= i;
			if( v > k ) break;
			for( int t = k / i ; t >= 1 ; t -- )
				f[t * i] |= f[t];
		}
	}
	for( int i = k ; i >= 1 ; i -- ){
		if( f[i] ){
			printf("%lld\n",i);
			for( int j = 1 ; j <= k ; j ++ ) cnt[j] = f[j] = 0;
			return;
		}
	}
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}