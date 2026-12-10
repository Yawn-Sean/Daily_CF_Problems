#include<bits/stdc++.h>
using namespace std;

#define int long long
#define double long double
#define MAXN 3005

int n,X[MAXN],Y[MAXN],p[MAXN],pos[MAXN],id[MAXN];
double dis[MAXN];

struct node{
	int x,y,i,j;
};

inline bool cmp( node A , node B ){
	return ( A.x * B.y - A.y * B.x ) > 0;
}

inline bool cmp2( int u , int v ){ return X[u] == X[v] ? Y[u] < Y[v] : X[u] < X[v]; }

vector<node> N;

signed main(){
	scanf("%lld",&n);
	for( int i = 1 ; i <= n ; i ++ ){
		scanf("%lld%lld",&X[i],&Y[i]),id[i] = i;
		dis[i] = sqrtl( X[i] * X[i] + Y[i] * Y[i] );
	}
	sort( id + 1 , id + n + 1 , cmp2 );
	for( int i = 1 ; i <= n ; i ++ ){
		for( int j = i + 1 ; j <= n ; j ++ ){
			int dx = X[j] - X[i],dy = Y[j] - Y[i];
			int tmp = dx;
			dx = -dy,dy = tmp;
			//dx = 0 的时候会有神秘 bug，需要跳过，本来这个事件就已经存在
			//哦原来是导致叉积不能正确排序。只要两个向量跨越整个半平面就会出事
			if( dy == 0 ) continue;
			if( dy < 0 ) dx = -dx,dy = -dy;
			int u = cmp2( i , j ) ? i : j,v = i + j - u;
			N.emplace_back( node{ dx , dy , u , v } );
			//swap( u , v )
		}
	}
	for( int i = 1 ; i <= n ; i ++ ) p[i] = id[i],pos[p[i]] = i;
		// for( int j = 1 ; j <= n ; j ++ ) cerr << p[j] << " ";
		// cerr << "\n";
	sort( N.begin() , N.end() , cmp );
	double last_arg = 0,ans = 0;
	for( int i = 0 ; i < N.size() ; i ++ ){
		int dy = N[i].y,dx = N[i].x;
		double now_arg = atan2( dy , dx );
		int u = p[n / 2 + 1],I = N[i].i,J = N[i].j;
		// cerr << I << " " << J << "\n";
		//圆心角是两倍圆周角
		double arg_c = 2 * ( now_arg - last_arg );
		double rad = dis[u] / 2;
		//arg_c * rad
		ans += arg_c * rad;
		// cerr << ans << "\n";
		last_arg = now_arg;
		swap( p[pos[I]] , p[pos[J]] );
		swap( pos[I] , pos[J] );	
		// for( int j = 1 ; j <= n ; j ++ ) cerr << p[j] << " ";
		// cerr << "\n";
	}
	int u = p[n / 2 + 1];
	double arg_c = 2 * ( acos(-1) - last_arg );
	double rad = dis[u] / 2;
	ans += arg_c * rad;
	printf("%.12Lf\n",ans);
	return 0;
}