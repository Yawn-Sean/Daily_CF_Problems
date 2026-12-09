#include<bits/stdc++.h>
using namespace std;

#define MAXN 200005

int n,p[MAXN],pos[MAXN],ans[MAXN];

signed main(){
	scanf("%d",&n);
	set<int> S;
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&p[i]),S.insert( p[i] );
	S.insert( n + 1 );
	for( int i = n ; i >= 1 ; i -- ){
		S.erase( p[i] );
		ans[i] = *S.lower_bound( p[i] ) - 1;
	}
	for( int i = 1 ; i <= n ; i ++ ) printf("%d ",ans[i]);
	return 0;
}