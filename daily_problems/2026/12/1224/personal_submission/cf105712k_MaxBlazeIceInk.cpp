#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 200005

int n,p[MAXN],f[MAXN],h[MAXN],c1[MAXN],c2[MAXN],cnt0[MAXN];
vector<int> E[MAXN];

void init( int x ){
	int flg = 1;
	for( int v : E[x] ){
		init( v ),flg &= f[v];
		if( !f[v] ){
			if( !c1[x] ) c1[x] = v;
			else if( !c2[x] ) c2[x] = v;
			cnt0[x] ++;
		}
	}
	f[x] = 1 - flg;
}

//如果只有我被翻转，会不会导致根被翻转
void calc( int x ){
	if( f[x] == 0 )
		for( int v : E[x] ) h[v] = 1;
	else{
		if( cnt0[x] == 1 && c1[x] && !c2[x] )
			h[c1[x]] = 1;
	}
	for( int v : E[x] ) h[v] &= h[x],calc( v );
}

int Ans;

inline void solve(){
	scanf("%lld",&n);
	for( int i = 2 ; i <= n ; i ++ ) scanf("%lld",&p[i]),E[p[i]].emplace_back( i );
	init( 1 ),h[1] = 1,calc( 1 );
	int c0 = 0,c22 = 0;
	for( int i = 1 ; i <= n ; i ++ ) c0 += f[i] == 0,c22 += f[i] == 0 && h[i] == 1;
	int Ans = c0 * c22;
	if( f[1] == 1 ) printf("%lld\n",n * n - Ans);
	else
	printf("%lld\n",Ans);
	for( int i = 1 ; i <= n ; i ++ ) f[i] = h[i] = c1[i] = c2[i] = cnt0[i] = 0,E[i].clear();
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}