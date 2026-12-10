#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 300005

int n,m,d[MAXN],x[MAXN];

signed main(){
	scanf("%lld%lld",&n,&m);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&d[i]);
	for( int i = 1 ; i < n ; i ++ )
		if( 2 * ( d[i] - d[i - 1] ) >= m ){ puts("impossible"); return 0; }
	if( 2 * ( d[n] - d[n - 1] ) > m ){ puts("impossible"); return 0; }
	//x[i] 表示至少要在 x 弄多少才能达成目标并回来
	x[n - 1] = 2 * ( d[n] - d[n - 1] );
	for( int i = n - 2 ; i >= 0 ; i -- ){
		int D = d[i + 1] - d[i];
		int v = ( x[i + 1] + m - 2 * D - 1 ) / ( m - 2 * D );
		//运 v 轮
		x[i] = x[i + 1] + 2 * v * D;
		if( x[i] > (int)1e9 ){ puts("many"); return 0; }
	}
	printf("%lld\n",x[0]);
	return 0;
}