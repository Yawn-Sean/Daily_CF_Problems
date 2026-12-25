#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 1000005

int n,q,a[MAXN],st[MAXN],top,L[MAXN],R[MAXN],to[MAXN],ls[MAXN],Ans[MAXN];
vector< pair<int,int> > qr[MAXN];

int add[MAXN << 2],sum[MAXN << 2],len[MAXN << 2];

void build( int t , int l , int r ){
	len[t] = r - l + 1;
	add[t] = sum[t] = 0;
	if( l == r ) return;
	int mid = ( l + r ) >> 1;
	build( t << 1 , l , mid );
	build( t << 1 | 1 , mid + 1 , r );
}

inline void update( int t , int k ){ sum[t] += len[t] * k,add[t] += k; }
inline void push_down( int t ){
	if( add[t] ) update( t << 1 , add[t] ),update( t << 1 | 1 , add[t] );
	add[t] = 0;
}

void modify( int t , int l , int r , int L , int R , int k ){
	if( L <= l && r <= R ){ update( t , k ); return; }
	push_down( t );
	int mid = ( l + r ) >> 1;
	if( L <= mid ) modify( t << 1 , l , mid , L , R , k );
	if( R > mid ) modify( t << 1 | 1 , mid + 1 , r , L , R , k );
	sum[t] = sum[t << 1] + sum[t << 1 | 1];
}

int query( int t , int l , int r , int L , int R ){
	if( L <= l && r <= R ) return sum[t];
	push_down( t );
	int mid = ( l + r ) >> 1;
	if( R <= mid ) return query( t << 1 , l , mid , L , R );
	if( L > mid ) return query( t << 1 | 1 , mid + 1 , r , L , R );
	return query( t << 1 , l , mid , L , R ) + query( t << 1 | 1 , mid + 1 , r , L , R );
}

//向左向右走唯一链
inline void solve(){
	for( int i = 1 ; i <= n ; i ++ ){
		while( top && a[i] > a[st[top]] ) to[st[top]] = i,ls[i] = st[top - 1] + 1,top --;
		st[++top] = i;
	} top = 0;
	build( 1 , 1 , n );
	for( int i = 1 ; i <= q ; i ++ ) qr[R[i]].emplace_back( make_pair( L[i] , i ) );
	for( int r = 1 ; r <= n ; r ++ ){
		if( ls[r] ){
			// cerr << ls[r] << " " << r - 1 << "\n";
			modify( 1 , 1 , n , ls[r] , r - 1 , 1 );
		}
		for( auto[l,id] : qr[r] )
			Ans[id] += query( 1 , 1 , n , l , r );
	}
	for( int i = 1 ; i <= n ; i ++ ) qr[i].clear(),ls[i] = 0;
}

signed main(){
	scanf("%lld%lld",&n,&q);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]);
	for( int i = 1 ; i <= q ; i ++ ) scanf("%lld%lld",&L[i],&R[i]);
	solve();
	reverse( a + 1 , a + n + 1 );
	for( int i = 1 ; i <= q ; i ++ ){
		int tmp = L[i];
		L[i] = n + 1 - R[i],R[i] = n + 1 - tmp;
	}
	solve();
	for( int i = 1 ; i <= q ; i ++ ) printf("%lld\n",Ans[i]);
	return 0;
}