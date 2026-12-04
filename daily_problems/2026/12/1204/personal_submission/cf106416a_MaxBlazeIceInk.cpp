 #include<bits/stdc++.h>
using namespace std;

#define MAXN 5005

int n,L,a[MAXN],b[MAXN],xs[MAXN],xcnt,tmpa[MAXN],tmpb[MAXN],id[MAXN];

inline int cmp( int x , int y ){ return a[x] < a[y]; }

signed main(){
	scanf("%d%d",&n,&L);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&a[i]);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&b[i]),id[i] = i;
	sort( id + 1 , id + n + 1 , cmp );
	//好难，不能切
	//直接得到最终目标位置
	bool flg = 1;
	for( int i = 2 ; i <= n ; i ++ ){
		if( b[id[i]] < b[id[1]] ) b[id[i]] += L;
		if( b[id[i]] < b[id[i - 1]] ) flg = 0;
	}
	if( !flg ){ puts("*"); return 0; }
	int ans = 2 * L;
	//?????
	for( int dx = -1 ; dx <= 1 ; dx ++ ){
		int cur = 0;
		for( int j = 1 ; j <= n ; j ++ )
			cur = max( cur , abs( a[id[j]] - b[id[j]] - dx * L ) );
		ans = min( ans , cur );
	}
	printf("%d\n",ans);
	return 0;
}