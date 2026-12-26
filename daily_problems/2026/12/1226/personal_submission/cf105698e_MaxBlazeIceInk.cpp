#include<bits/stdc++.h>
using namespace std;

#define MAXN 1000005

int nodecnt;
int n,p[MAXN],id[20][MAXN],f[MAXN * 20],z[MAXN];
set<int> differ[MAXN];

int find( int x ){ return f[x] == x ? x : f[x] = find( f[x] ); }

void link_down( int i , int j , int p ){
	int u = id[p][i],v = id[p][j];
	if( find( u ) == find( v ) ) return;
	f[find( u )] = find( v );
	// cerr << "link" << i << " " << j << " " << p << "\n";
	if( p == 0 ) return;
	link_down( i , j , p - 1 ),link_down( i + ( 1 << ( p - 1 ) ) , j + ( 1 << ( p - 1 ) ) , p - 1 );
}

inline int check( int i , int j ){
	if( find( id[0][i] ) == find( id[0][j] ) ) return 1;
	if( differ[find( id[0][j] )].find( find( id[0][i] ) ) != differ[find( id[0][j] )].end() ) return 0;
	return -1;
}

signed main(){
	scanf("%d",&n);
	for( int j = 0 ; j < 20 ; j ++ )
		for( int i = 1 ; i + ( 1 << j ) - 1 <= n ; i ++ ) id[j][i] = ++nodecnt;
	for( int i = 1 ; i <= nodecnt ; i ++ ) f[i] = i;
	for( int i = 1 ; i <= n ; i ++ ){
		scanf("%d",&p[i]);
		if( i > 1 ){
			int l = i,r = 1,tmp = p[i];
			for( int t = 19 ; t >= 0 ; t -- ){
				if( tmp >= ( 1 << t ) ){
					link_down( l , r , t );
					tmp -= 1 << t,l += 1 << t,r += 1 << t;
				}
			}
		}
	}
	//单点的不同信息在最后同一打连通块处理
	for( int i = 2 ; i <= n ; i ++ ){
		int u = find( id[0][i + p[i]] ),v = find( id[0][p[i] + 1] );
		// cerr << i << " " << find( i ) << "\n";
		differ[u].insert( v );
		differ[v].insert( u );
		// cerr << "differ" << find( i + p[i] ) << " " << find( p[i] + 1 ) << "\n";
	}
	printf("%d ",n - 1);
	for( int x = 2 , k = 1 ; x < n ; x ++ ){
		if( x + z[x - k + 1] < k + z[k] ) z[x] = z[x - k + 1];
		else{
			z[x] = k + z[k] - x;
			if( z[x] < 0 ) z[x] = 0;
			while( x + z[x] < n && check( x + z[x] + 1 , z[x] + 2 ) == 1 ) z[x] ++;
			k = x;
		}
		int u = z[x] + 2,v = x + z[x] + 1;
		// cerr << z[x] << " " << find( u ) << " " << find( v ) << "\n";
		if( v == n + 1 || check( u , v ) == 0 ) printf("%d ",z[x]);
		else printf("-1 ");
	}
	return 0;
}