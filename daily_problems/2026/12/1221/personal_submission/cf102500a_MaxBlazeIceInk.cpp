#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 1000005

int n,w,pans[MAXN],d[MAXN],a[MAXN],cnt[MAXN];
set<int> S;

signed main(){
	scanf("%lld%lld",&n,&w);
	cnt[0] = n; S.insert( 0 );
	for( int i = 1 ; i <= w ; i ++ ){
		int k; scanf("%lld",&k);
		for( int j = 1 ; j <= k ; j ++ ){
			int x; scanf("%lld",&x);
			//ans[x] = pans[x] + d[a[x]]
			int real_ans = pans[x] + d[a[x]];
			cnt[a[x]] --;
			if( cnt[a[x]] == 0 ) S.erase( a[x] );
			a[x] ++;
			cnt[a[x]] ++;
			if( cnt[a[x]] == 1 ) S.insert( a[x] );
			pans[x] = real_ans - d[a[x]];
		}
		set<int>::reverse_iterator it = S.rbegin();
		int sum = 0;
		while( it != S.rend() ){
			d[*it] += sum;
			sum += cnt[*it];
			it ++;
		}
		// for( int i = 1 ; i <= n ; i ++ ) printf("%d\n",( pans[i] + d[a[i]] ));
	}
	for( int i = 1 ; i <= n ; i ++ ) printf("%.12lf\n",1.0 * ( pans[i] + d[a[i]] ) / w + 1);
	return 0;
}