#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 200005

int n,D,X[MAXN],Y[MAXN],id[MAXN],rk[MAXN],w[MAXN];

inline bool cmp( int x , int y ){
	return X[x] * Y[y] - X[y] * Y[x] > 0;
}

inline bool cmp2( int x , int y ){
	return ( X[x] - D ) * Y[y] - ( X[y] - D ) * Y[x] < 0;
}

int tr[MAXN];

inline void add( int x , int k ){ for( ; x <= n ; x += x & -x ) tr[x] += k; }
inline int sum( int x ){ int ret = 0; for( ; x ; x -= x & -x ) ret += tr[x]; return ret; }

signed main(){
	scanf("%lld%lld",&n,&D);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld%lld%lld",&X[i],&Y[i],&w[i]),id[i] = i;
	sort( id + 1 , id + n + 1 , cmp );
	for( int i = 1 ; i <= n ; i ++ ) rk[id[i]] = i;
	// for( int i = 1 ; i <= n ; i ++ ) cerr << rk[i] << "\n";
	for( int i = 1 ; i <= n ; i ++ ) id[i] = i;
	sort( id + 1 , id + n + 1 , cmp2 );
	int ans = 0;
	for( int i = 1 ; i <= n ; i ++ ){
		// cerr << id[i] << "\n";
		ans += w[id[i]] * ( sum( n ) - sum( rk[id[i]] ) );
		add( rk[id[i]] , w[id[i]] );
	}
	printf("%lld\n",ans);
	return 0;
}