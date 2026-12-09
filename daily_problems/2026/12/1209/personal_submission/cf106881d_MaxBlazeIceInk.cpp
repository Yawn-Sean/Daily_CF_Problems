#include<bits/stdc++.h>
#include<cassert>

using namespace std;
#define MAXN 1005

#define int long long
int n,p[MAXN];

const int V = 31;

inline int In(){
	int x; scanf("%lld",&x);
	return x;
}

inline int Ask( int x ){
	printf("query %lld\n",x);
	fflush( stdout );
	return In();
}

signed main(){
	scanf("%lld",&n);
	int st = Ask( 0 );
	p[1] = st;
	int x = 0;
	for( int i = 2 ; i <= n ; i ++ ){
		int l = 0,r = V,ans = -1,res = 0;
		while( l <= r ){
			int mid = ( l + r ) >> 1;
			int tmp = x;
			for( int k = 0 ; k <= mid ; k ++ )
				if( !( tmp >> k & 1 ) ) tmp ^= 1ll << k;
			if( ( res = Ask( tmp ) ) != p[i - 1] ) ans = mid,r = mid - 1;
			else l = mid + 1;
		}
		// assert( ans != -1 );
		// assert( !( x >> ans & 1 ) );
		//在 ans 处拧，ans 以下全置 0
		// cerr << ans << "\n";
		for( int k = 0 ; k < ans ; k ++ ) if( x >> k & 1 ) x ^= 1ll << k;
		x ^= 1ll << ans;
		p[i] = Ask( x );
	}
	printf("answer");
	for( int i = 1 ; i <= n ; i ++ ) printf(" %lld",p[i]);
	puts("");
	fflush( stdout );
	return 0;
}

//3 1 2
//3 1 0 2