#include<bits/stdc++.h>
using namespace std;

#define MAXN 200005

int n,m,deg[MAXN],ans[MAXN];
vector<int> E[MAXN];

inline void clear(){
	
	for( int i = 1 ; i <= n ; i ++ ) deg[i] = ans[i] = 0,E[i].clear();
}

inline void solve(){
	scanf("%d%d",&n,&m);
	for( int i = 1 ; i <= m ; i ++ ){
		int u,v; scanf("%d%d",&u,&v);
		E[u].emplace_back( v ),deg[v] ++;
	}
	int u = 0,v = 0;
	for( int i = 1 ; i < n ; i ++ ){
		if( E[i].size() != n - i ){
			sort( E[i].begin() , E[i].end() );
			int p = i + 1;
			for( int w : E[i] ){
				if( w != p ){ u = i,v = p; break; }
				p ++;
			}	
			if( !E[i].size() ) u = i,v = i + 1;
			else u = i,v = p;
			if( u ) break;
		}
	}
	if( !u ){ puts("No"); clear(); return; }
	puts("Yes");
	// cerr << u << " " << v << "\n";
	for( int i = 1 , p = 3 ; i <= n ; i ++ ) if( i != u && i != v ) ans[i] = p,p ++;
	ans[u] = 1,ans[v] = 2;
	for( int i = 1 ; i <= n ; i ++ ) printf("%d ",ans[i]); puts("");
	swap( ans[u] , ans[v] );
	for( int i = 1 ; i <= n ; i ++ ) printf("%d ",ans[i]); puts("");
	for( int i = 1 ; i <= n ; i ++ ) deg[i] = ans[i] = 0,E[i].clear();
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}