#include<bits/stdc++.h>
using namespace std;

#define MAXN 300005

int n,a[MAXN],b[MAXN],cnt[MAXN];

inline void solve(){
	scanf("%d",&n);
	map< pair<int,int> , int > M;
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d%d",&a[i],&b[i]),cnt[a[i]] ++,cnt[b[i]] ++;
	for( int i = 1 ; i <= n ; i ++ ){
		if( a[i] > b[i] ) swap( a[i] , b[i] );
		M[make_pair( a[i] , b[i] )] ++;
	}
	vector< pair<int,int> > ans;
	for( int i = 1 ; i <= n ; i ++ ){
		//a[i],b[i] 是坏的
		if( M[make_pair( a[i] , b[i] )] >= 2 ) continue;
		if( a[a[i]] == b[i] || b[a[i]] == b[i] || a[b[i]] == a[i] || b[b[i]] == a[i] ) continue;
		if( cnt[a[i]] + cnt[b[i]] == n - 1 ){
			ans.emplace_back( make_pair( a[i] , b[i] ) );
		}
	}
	printf("%d\n",ans.size());
	sort( ans.begin() , ans.end() );
	for( pair<int,int> p : ans ) printf("%d %d\n",p.first,p.second);
	for( int i = 1 ; i <= n ; i ++ ) cnt[i] = 0;
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}