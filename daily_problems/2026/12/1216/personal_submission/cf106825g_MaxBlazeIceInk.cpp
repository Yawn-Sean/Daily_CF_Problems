#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 200005

int n,a[MAXN],m;

//诈骗

inline bool check( int x ){
	//[0,x) 全 <= 1 能否可能
	int c = 0;
	for( int i = 1 ; i < n ; i ++ ){
		if( a[i] <= x ) continue;
		c += a[i] - x;
	}
	return c >= m - a[n];
}

signed main(){
	scanf("%lld",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]);
	sort( a + 1 , a + n + 1 );
	scanf("%lld",&m);
	if( m <= a[n] ){ puts("-1"); return 0; }
	int l = 1,r = a[n],ans = 0;
	while( l <= r ){
		int mid = ( l + r ) >> 1;
		if( check( mid ) ) ans = mid,l = mid + 1;
		else r = mid - 1;
	}
	printf("%lld\n",ans);
	return 0;
}