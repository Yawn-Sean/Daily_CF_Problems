#include<bits/stdc++.h>
using namespace std;

#define MAXN 300005

int n,m,c[MAXN],f[MAXN],vis[MAXN],V[MAXN],cta[MAXN];
vector<int> E[MAXN];

int find( int x ){ return f[x] == x ? x : f[x] = find( f[x] ); }

void dfs( int x , int fa , int rt ){
	V[x] = 1;
	if( vis[x] && x != rt ) return;
	for( int v : E[x] ){
		if( v == fa ) continue;
		if( V[v] ) continue;
		printf("%d %d\n",x,v);
		dfs( v , x , rt );
	}
}

signed main(){
	scanf("%d%d",&n,&m);
	for( int i = 1 ; i <= m ; i ++ ){
		int u,v; scanf("%d%d",&u,&v);
		E[u].emplace_back( v ),E[v].emplace_back( u );
	}
	int k; scanf("%d",&k);
	for( int i = 1 ; i <= k ; i ++ ){
		int x; scanf("%d",&x);
		vis[x] = 1;
	}
	for( int i = 1 ; i <= n ; i ++ ) f[i] = i;
	for( int u = 1 ; u <= n ; u ++ ){
		for( int v : E[u] ){
			if( vis[u] || vis[v] ) continue;
			if( find( u ) != find( v ) ){
				f[find( u )] = find( v );
			}
		}
	}
	for( int i = 1 ; i <= n ; i ++ ){
		if( vis[i] ){
			vector<int> A;
			for( int v : E[i] ){
				if( !vis[v] ){
					if( !cta[find( v )] ) cta[find( v )] = 1,A.emplace_back( find( v ) );
				}
			}
			for( int ele : A ) cta[ele] = 0,c[ele] ++;
		}
	}
	int r = 0;
	for( int i = 1 ; i <= n ; i ++ ){
		if( !vis[i] && find( i ) == i && c[i] == k ){ r = i; break; }
	}
	if( !r ){ puts("NO"); return 0; }
	printf("YES\n%d\n",r);
	dfs( r , 0 , r );
	for( int i = 1 ; i <= n ; i ++ ){
		if( vis[i] ) dfs( i , 0 , i );
	}
	return 0;
}