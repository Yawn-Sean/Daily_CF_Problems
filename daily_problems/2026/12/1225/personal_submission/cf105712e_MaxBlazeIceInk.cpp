#include<bits/stdc++.h>
using namespace std;

#define MAXN 105
int n,m,a[MAXN][MAXN],b[MAXN][MAXN],d[MAXN][MAXN],dx[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};

inline bool judge( int i , int j ){
	if( d[i][j] != a[i][j] ) return 0;
	if( i && d[i - 1][j] != a[i - 1][j] ) return 0;
	if( j && d[i][j - 1] != a[i][j - 1] ) return 0;
	return 1;
}

inline void solve(){
	//直接暴力硬做
	scanf("%d%d",&n,&m);
	for( int i = 0 ; i < n ; i ++ )
		for( int j = 0 ; j < m ; j ++ ) d[i][j] = 0,scanf("%d",&a[i][j]),b[i][j] = ( i + j ) % 2 ? 5 : 3;
	vector< pair<int,int> > P;
	for( int i = 0 ; i < n ; i ++ ){
		for( int j = 0 ; j < m ; j ++ ){
			// cerr << i << " " << j << "\n";
			while( !judge( i , j ) ){
				d[i][j] = ( d[i][j] + 1 ) % b[i][j];
				for( int k = 0 ; k < 4 ; k ++ ){
					int ni = i + dx[k][0],nj = j + dx[k][1];
					if( ni < 0 || nj < 0 || ni >= n || nj >= m ) continue;
					d[ni][nj] = ( d[ni][nj] + 1 ) % b[ni][nj];
				}
				P.emplace_back( make_pair( i + 1 , j + 1 ) );
			}
		}
	}
	printf("%d\n",P.size());
	for( auto [x,y] : P ) printf("%d %d\n",x,y);
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}