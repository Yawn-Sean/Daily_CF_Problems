#include<bits/stdc++.h>
using namespace std;

#define MAXN 400005
#define int long long

typedef pair<int,int> pii;
#define fi first
#define se second
#define mod1 998244353
#define mod2 1000000007
#define mp make_pair

inline int reduce( int x , int mod ){ return x < 0 ? x + mod : x; }

inline pii operator +( pii A , pii B ){ return mp( reduce( A.fi + B.fi - mod1 , mod1 ) , reduce( A.se + B.se - mod2 , mod2 ) ); }
inline pii operator -( pii A , pii B ){ return mp( reduce( A.fi - B.fi , mod1 ) , reduce( A.se - B.se , mod2 ) ); }
inline pii operator *( pii A , pii B ){ return mp( A.fi * B.fi % mod1 , A.se * B.se % mod2 ); }
inline bool operator ==( pii A , pii B ){ return A.fi == B.fi && A.se == B.se; }

int n,m,q,a[MAXN],b[MAXN],to[18][MAXN],mat[MAXN];
pii prea[MAXN],preb[MAXN],pw[MAXN];

inline pii Hasha( int l , int r ){ return prea[r] - prea[l - 1] * pw[r - l + 1]; }
inline pii Hashb( int l , int r ){ return preb[r] - preb[l - 1] * pw[r - l + 1]; }
inline int geta( int x ){ return x % n == 0 ? n : x % n; }
inline int getb( int x ){ return x % m == 0 ? m : x % m; }

signed main(){
	pw[0] = mp( 1 , 1 );
	for( int i = 1 ; i < MAXN ; i ++ ) pw[i] = pw[i - 1] * mp( 29 , 31 );
	scanf("%lld%lld",&n,&m);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]),a[i] = 9 - a[i];
	for( int i = n + 1 ; i <= n + m ; i ++ ) a[i] = a[i % n == 0 ? n : i % n];
	for( int i = 1 ; i <= m ; i ++ ) scanf("%lld",&b[i]);
	for( int i = 1 ; i <= n + m ; i ++ ) prea[i] = prea[i - 1] * mp( 29 , 31 ) + mp( a[i] + 1 , a[i] + 1 );
	for( int i = 1 ; i <= m ; i ++ ) preb[i] = preb[i - 1] * mp( 29 , 31 ) + mp( b[i] + 1 , b[i] + 1 );
	for( int i = 1 ; i <= n ; i ++ ){
		int l = 0,r = m,ans = 0;
		while( l <= r ){
			int mid = ( l + r ) >> 1;
			if( Hasha( i , i + mid - 1 ) == Hashb( 1 , mid ) ) ans = mid,l = mid + 1;
			else r = mid - 1;
		}
		if( ans < m ) mat[i] = ans;
		else to[0][i] = ( i + m == n ? i + m : ( i + m ) % n );
	}
	for( int j = 1 ; j < 18 ; j ++ )
		for( int i = 1 ; i <= n ; i ++ ) to[j][i] = to[j - 1][to[j - 1][i]];
	scanf("%lld",&q);
	for( int i = 1 ; i <= q ; i ++ ){
		int d; scanf("%lld",&d);
		int v = ( 9 - a[geta( d )] + b[getb( d )] ) % 10;
		int sta = geta( d ),stb = getb( d );
		int len = m - stb,l = 0,r = len,ans = 0;
		while( l <= r ){
			int mid = ( l + r ) >> 1;
			if( Hasha( sta + 1 , sta + mid ) == Hashb( stb + 1 , stb + mid ) ) ans = mid,l = mid + 1;
			else r = mid - 1;
		}
		int val = 0;
		if( ans < len ) val = 9 - a[sta + ans + 1] + b[stb + ans + 1];
		else{
			int now = sta + len + 1 == n ? n : ( sta + len + 1 ) % n,pos = d + len + 1;
			for( int j = 17 ; j >= 0 ; j -- )
				if( to[j][now] ) now = to[j][now],pos += m * ( 1 << j );	
			pos += mat[now];
			val = 9 - a[geta( pos )] + b[getb( pos )];
		}
		if( val >= 10 ) v = ( v + 1 ) % 10;
		printf("%lld\n",v);
	}
	return 0;
}