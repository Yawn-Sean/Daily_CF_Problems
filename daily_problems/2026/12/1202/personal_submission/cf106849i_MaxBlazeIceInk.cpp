#include<bits/stdc++.h>
#include<cassert>
using namespace std;

#define MAXN 800005

int n,q,X1[MAXN],Y1[MAXN],X2[MAXN],Y2[MAXN],id[MAXN],X[MAXN],Y[MAXN],R[MAXN],tim[MAXN],Ans[MAXN];
int xcnt,ycnt,xs[MAXN],ys[MAXN],Fa[19][MAXN];

inline bool cmp( int x , int y ){ return ( X2[x] - X1[x] ) * ( Y2[x] - Y1[x] ) > ( X2[y] - X1[y] ) * ( Y2[y] - Y1[y] ); }

struct node{ int l,r,id,coef; };
vector<node> T[MAXN];
vector< pair<int,int> > Q[MAXN];

vector<int> st[MAXN << 2];

void modify( int t , int l , int r , int L , int R , int v , int p ){
	if( L <= l && r <= R ){
		if( p > 0 ) st[t].emplace_back( v );
		else{
			assert( st[t].size() );
			st[t].pop_back();
		}
		return;
	}
	int mid = ( l + r ) >> 1;
	if( L <= mid ) modify( t << 1 , l , mid , L , R , v , p );
	if( R > mid ) modify( t << 1 | 1 , mid + 1 , r , L , R , v , p );
}

inline int Max( int x , int y ){ return tim[x] > tim[y] ? x : y; }

int query( int t , int l , int r , int x ){
	if( l == r ) return st[t].size() ? st[t].back() : 0;
	int mid = ( l + r ) >> 1;
	if( x <= mid ) return Max( st[t].size() ? st[t].back() : 0 , query( t << 1 , l , mid , x ) );
	else return Max( st[t].size() ? st[t].back() : 0 , query( t << 1 | 1 , mid + 1 , r , x ) );
}

inline int In( int p , int id ){ return xs[X1[p]] < X[id] - R[id] + 1 && xs[X2[p]] > X[id] + R[id] - 1 && ys[Y1[p]] < Y[id] - R[id] + 1 && ys[Y2[p]] > Y[id] + R[id] - 1; }

signed main(){
	scanf("%d",&n);
	for( int i = 1 ; i <= n ; i ++ ){
		scanf("%d%d%d%d",&X1[i],&Y1[i],&X2[i],&Y2[i]),id[i] = i;
		xs[++xcnt] = X1[i],xs[++xcnt] = X2[i];
		ys[++ycnt] = Y1[i],ys[++ycnt] = Y2[i];
	}
	scanf("%d",&q);
	for( int i = 1 ; i <= q ; i ++ ){
		scanf("%d%d%d",&X[i],&Y[i],&R[i]);
		xs[++xcnt] = X[i] - R[i] + 1;
		xs[++xcnt] = X[i] + R[i] - 1;
		ys[++ycnt] = Y[i] - R[i] + 1;
		ys[++ycnt] = Y[i] + R[i] - 1;
	}
	sort( xs + 1 , xs + xcnt + 1 );
	xcnt = unique( xs + 1 , xs + xcnt + 1 ) - ( xs + 1 );
	sort( ys + 1 , ys + ycnt + 1 );
	ycnt = unique( ys + 1 , ys + ycnt + 1 ) - ( ys + 1 );
	for( int i = 1 ; i <= n ; i ++ ){
		X1[i] = lower_bound( xs + 1 , xs + xcnt + 1 , X1[i] ) - xs;
		X2[i] = lower_bound( xs + 1 , xs + xcnt + 1 , X2[i] ) - xs;
		Y1[i] = lower_bound( ys + 1 , ys + ycnt + 1 , Y1[i] ) - ys;
		Y2[i] = lower_bound( ys + 1 , ys + ycnt + 1 , Y2[i] ) - ys;
		T[X1[i]].emplace_back( node{ Y1[i] , Y2[i] , i , 1 } );
		// cerr << "?" << i << " " << X1[i] << " " << xcnt << "\n";
		T[X2[i] + 1].emplace_back( node{ Y1[i] , Y2[i] , i , -1 } );
	}
	for( int i = 1 ; i <= q ; i ++ ){
		int x = lower_bound( xs + 1 , xs + xcnt + 1 , X[i] - R[i] + 1 ) - xs;
		int y = lower_bound( ys + 1 , ys + ycnt + 1 , Y[i] - R[i] + 1 ) - ys;
		Q[x].emplace_back( make_pair( y , i ) );
	}
	T[0].emplace_back( node{ 1 , ycnt , 0 , 1 } );
	// for( node N : T[5] ) cerr << "!" << N.id << " " << N.coef << "\n";
	for( int i = 0 ; i <= xcnt ; i ++ ){
		for( node N : T[i] )
			if( N.coef == -1 )
				modify( 1 , 1 , ycnt , N.l , N.r , N.id , N.coef );
		for( node N : T[i] ){
			// cerr << "encounter" << N.id << "\n";
			if( N.coef == 1 ){
				Fa[0][N.id] = query( 1 , 1 , ycnt , N.l ),tim[N.id] = i;
				// cerr << N.id << " " << Fa[0][N.id] << "\n";
				for( int j = 1 ; j < 19 ; j ++ )
					Fa[j][N.id] = Fa[j - 1][Fa[j - 1][N.id]];
			}
		}
		for( node N : T[i] )
			if( N.coef == 1 )
				modify( 1 , 1 , ycnt , N.l , N.r , N.id , N.coef );
		for( auto [y,id] : Q[i] ){
			int st = query( 1 , 1 , ycnt , y );
			// cerr << st << "\n";
			for( int i = 18 ; i >= 0 ; i -- ){
				if( Fa[i][st] ){
					int p = Fa[i][st];
					if( !In( p , id ) ){
						st = p;
					}
				}
			}
			if( In( st , id ) ) Ans[id] = st;
			else Ans[id] = Fa[0][st];
		}
	}
	for( int i = 1 ; i <= q ; i ++ ) if( !Ans[i] ) puts("*"); else printf("%d\n",Ans[i]);
	return 0;
}