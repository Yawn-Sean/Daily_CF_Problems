#include<bits/stdc++.h>
using namespace std;

#define MAXN 2000005

int n,m,f[MAXN];
char s[MAXN],t[MAXN];

int find( int x ){ return f[x] == x ? x : f[x] = find( f[x] ); }

signed main(){
	scanf("%d%d",&n,&m);
	for( int i = 0 ; i < n + m ; i ++ ) f[i] = i;
	//并查集一个一个合并，最后一个不能合上就行
	int idx = 0;
	for( int i = 0 ; i < n + m ; i ++ ){
		int u = i % n,v = n + i % m;
		if( find( u ) != find( v ) ){
			f[find( u )] = find( v ),idx = i;
		}
	}
	// cerr << idx << "\n";
	for( int i = 0 ; i < n + m ; i ++ ) f[i] = i;
	for( int i = 0 ; i < idx ; i ++ ){
		int u = i % n,v = n + i % m;
		if( find( u ) != find( v ) ){
			f[find( u )] = find( v );
		}
	}
	int rt = find( n + idx % m );
	for( int i = 0 ; i < n ; i ++ ) printf("%c",find( i ) == find( rt ) ? 'b' : 'a' );
	puts("");
	for( int i = 0 ; i < m ; i ++ ) printf("%c",find( i + n ) == find( rt ) ? 'b' : 'a' );
	return 0;
}