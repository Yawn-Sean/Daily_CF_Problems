#include<bits/stdc++.h>
using namespace std;

#define int long long
#define double long double
#define MAXN 1000005
#define INF (int)1e12

int n,m,k,a[MAXN],minb[MAXN],dis[MAXN],vis[MAXN],pcnt;
pair<double,double> st[MAXN],ps[MAXN];
int top;
vector< pair<int,int> > E[MAXN];

inline void clear(){
	for( int i = 1 ; i <= n ; i ++ ) a[i] = dis[i] = vis[i] = 0,E[i].clear();
	pcnt = top = 0;
}

inline pair<double,double> inter( double k1 , double b1 , double k2 , double b2 ){
	//k1x + b1 = k2x + b2
	double x = ( b2 - b1 ) / ( k1 - k2 );
	return make_pair( x , k1 * x + b1 );
}

inline bool Right( pair<double,double> p ,  double k , double b ){
	return k * p.first + b > p.second;
}

inline void solve(){
	scanf("%lld%lld%lld",&n,&m,&k);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]),dis[i] = INF,vis[i] = 0;
	for( int i = 1 ; i <= m ; i ++ ){
		int u,v,w;
		scanf("%lld%lld%lld",&u,&v,&w);
		E[u].emplace_back( make_pair( v , w ) );
	}
	priority_queue< pair<int,int> , vector< pair<int,int> > , greater< pair<int,int> > > Q;
	Q.push( make_pair( dis[1] = 0 , 1 ) );
	while( !Q.empty() ){
		int u = Q.top().second; Q.pop();
		if( vis[u] ) continue;
		vis[u] = 1;
		for( auto [v,w] : E[u] ){
			if( dis[v] > dis[u] + w ){
				dis[v] = dis[u] + w;
				if( !vis[v] ) Q.push( make_pair( dis[v] , v ) );
			}
		}	
	}
	if( dis[n] == INF ){
		puts("-1");
		clear();
		return;
	}
	vector<int> ks;
	for( int i = 1 ; i <= n ; i ++ ){
		ks.emplace_back( a[i] );
		minb[a[i]] = min( minb[a[i]] , dis[i] );
	}
	sort( ks.begin() , ks.end() );
	//必须去重！
	ks.erase( unique( ks.begin() , ks.end() ) , ks.end() );
	reverse( ks.begin() , ks.end() );
	for( int k : ks ){
		while( top > 1 && !Right( inter( st[top].first , st[top].second , (double)1.0 * k / 1e6 , minb[k] ) , st[top - 1].first , st[top - 1].second ) )
			top --;
		st[++top] = make_pair( (double)1.0 * k / 1e6 , minb[k] );
	}
	ps[++pcnt] = make_pair( -INF , st[1].first * -INF + st[1].second );
	for( int i = 1 ; i < top ; i ++ ){
		pair<double,double> p = inter( st[i].first , st[i].second , st[i + 1].first , st[i + 1].second );
		ps[++pcnt] = p;
	}
	ps[++pcnt] = make_pair( INF , st[top].first * INF + st[top].second );
	// for( int i = 1 ; i <= top ; i ++ ) cerr << st[i].first << " " << st[i].second << "\n";
	double ans = dis[n];
	for( int i = 1 ; i <= k ; i ++ ){
		int l = 1,r = pcnt - 1,res = 0;
		while( l <= r ){
			int mid = ( l + r ) >> 1;
			if( ans >= ps[mid].first ) res = mid,l = mid + 1;
			else r = mid - 1;
		}
		// double k = ( ps[res + 1].second - ps[res].second ) / ( ps[res + 1].first - ps[res].first );
		// double v = k * ( ans - ps[res].first ) + ps[res].second;
		//使用已知直线不掉精度
		double v = ans * st[res].first + st[res].second;
		if( v < ans ) ans = v;
		else break;
	}
	printf("%.12Lf\n",ans);
	for( int k : ks ) minb[k] = INF;
	clear();
	return;
}

signed main(){
	for( int i = 1 ; i < MAXN ; i ++ ) minb[i] = INF;
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}