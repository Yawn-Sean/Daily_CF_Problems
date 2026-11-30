#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 200005
#define INF (int)1e9

int n,w[MAXN],minn[MAXN],ans = INF,ans2 = 0,cmin[MAXN];
vector<int> E[MAXN];

void dfs( int x , int fa ){
	int c1 = INF,c2 = INF;
	for( int v : E[x] ){
		if( v == fa ) continue;
		dfs( v , x );
		if( minn[v] + 1 <= c1 ) c2 = c1,c1 = minn[v] + 1;
		else if( minn[v] + 1 <= c2 ) c2 = minn[v] + 1;
	}
	ans = min( ans , c1 + c2 );
	if( w[x] ) ans = min( ans , c1 );
	minn[x] = c1;
	if( w[x] ) minn[x] = 0;
}

void calc( int x , int fa ){
	int c1 = INF,c2 = INF;
	map<int,int> M;
	for( int v : E[x] ){
		if( v == fa ) continue;
		calc( v , x );
		if( minn[v] + 1 <= c1 ) c2 = c1,c1 = minn[v] + 1;
		else if( minn[v] + 1 <= c2 ) c2 = minn[v] + 1;
	}
	for( int v : E[x] ){
		if( v == fa ) continue;
		M[minn[v] + 1] += cmin[v];
	}
	if( c1 + c2 == ans ){
		if( c1 == c2 ) ans2 += M[c1] * ( M[c1] - 1 ) / 2;
		else ans2 += M[c1] * M[c2];
	}
	minn[x] = c1;
	if( w[x] ){
		if( c1 == ans ) ans2 += M[c1];
	}
	// cerr << x << " " << ans2 << "\n";
	if( w[x] ) minn[x] = 0,cmin[x] = 1;
	else{
		for( int v : E[x] ){
			if( v == fa ) continue;
			if( minn[v] + 1 == c1 ) cmin[x] += cmin[v];
		}
	}
}

signed main(){
	scanf("%lld",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&w[i]);
	for( int i = 1 ; i < n ; i ++ ){
		int u,v; scanf("%lld%lld",&u,&v);
		E[u].emplace_back( v ),E[v].emplace_back( u );
	}
	for( int i = 1 ; i <= n ; i ++ ) minn[i] = INF;
	dfs( 1 , 0 );
	for( int i = 1 ; i <= n ; i ++ ) minn[i] = INF;
	calc( 1 , 0 );
	printf("%lld %lld\n",ans,ans2);
	return 0;
}