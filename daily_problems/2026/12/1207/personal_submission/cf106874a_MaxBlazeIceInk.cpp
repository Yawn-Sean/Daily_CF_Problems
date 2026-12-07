#include<bits/stdc++.h>
using namespace std;

#define MAXN 100005

int n,q,f[MAXN];
char s[MAXN];

int find( int x ){ return f[x] == x ? x : f[x] = find( f[x] ); }

signed main(){
	scanf("%d%d%s",&n,&q,s + 1);
	for( int i = 1 ; i <= n + 1 ; i ++ ) f[i] = i;
	for( int i = 1 ; i <= n ; i ++ ){
		int c = 0;
		for( int j = i ; j <= n ; j ++ ){
			if( s[j] == s[i] ) c ++;
			else break;
			if( c == s[i] - '0' ) break;
		}
		if( c == s[i] - '0' ){
			int u = i,v = i + s[i] - '0';
			// cerr << u << " " << v << "\n";
			if( find( u ) != find( v ) ) f[find( u )] = find( v );
		}
	}
	for( int i = 1 ; i <= q ; i ++ ){
		int l,r; scanf("%d%d",&l,&r);
		if( find( l ) == find( r + 1 ) ) puts("YES");
		else puts("NO");
	}
	return 0;
}